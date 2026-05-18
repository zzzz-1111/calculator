#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/event.hpp>
#include <vector>
#include <random>
#include <chrono>
#include <string>

using namespace ftxui;

struct Point {
    int x, y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class SnakeGame {
public:
    SnakeGame() : width(30), height(15), score(0), game_over(false), paused(false) {
        reset();
    }

    void reset() {
        snake.clear();
        snake.push_back({width / 2, height / 2});
        snake.push_back({width / 2, height / 2 + 1});
        snake.push_back({width / 2, height / 2 + 2});
        direction = Direction::UP;
        next_direction = Direction::UP;
        score = 0;
        game_over = false;
        paused = false;
        spawnFood();
    }

    void update() {
        if (game_over || paused) return;

        direction = next_direction;

        Point head = snake.front();
        Point new_head;

        switch (direction) {
            case Direction::UP:    new_head = {head.x, head.y - 1}; break;
            case Direction::DOWN:  new_head = {head.x, head.y + 1}; break;
            case Direction::LEFT:  new_head = {head.x - 1, head.y}; break;
            case Direction::RIGHT: new_head = {head.x + 1, head.y}; break;
        }

        if (checkCollision(new_head)) {
            game_over = true;
            return;
        }

        snake.insert(snake.begin(), new_head);

        if (new_head == food) {
            score += 10;
            spawnFood();
        } else {
            snake.pop_back();
        }
    }

    void setDirection(Direction dir) {
        if ((direction == Direction::UP && dir != Direction::DOWN) ||
            (direction == Direction::DOWN && dir != Direction::UP) ||
            (direction == Direction::LEFT && dir != Direction::RIGHT) ||
            (direction == Direction::RIGHT && dir != Direction::LEFT)) {
            next_direction = dir;
        }
    }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getScore() const { return score; }
    bool isGameOver() const { return game_over; }
    bool isPaused() const { return paused; }
    const std::vector<Point>& getSnake() const { return snake; }
    Point getFood() const { return food; }

    void togglePause() { paused = !paused; }

private:
    enum class Direction { UP, DOWN, LEFT, RIGHT };

    int width, height;
    std::vector<Point> snake;
    Point food;
    Direction direction;
    Direction next_direction;
    int score;
    bool game_over;
    bool paused;

    bool checkCollision(const Point& p) {
        if (p.x < 0 || p.x >= width || p.y < 0 || p.y >= height) {
            return true;
        }
        for (size_t i = 0; i < snake.size() - 1; ++i) {
            if (snake[i] == p) return true;
        }
        return false;
    }

    void spawnFood() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, width - 1);
        std::uniform_int_distribution<> dis2(0, height - 1);

        do {
            food = {dis(gen), dis2(gen)};
        } while (isSnakePosition(food));
    }

    bool isSnakePosition(const Point& p) {
        for (const auto& segment : snake) {
            if (segment == p) return true;
        }
        return false;
    }
};

int main() {
    printf("\033[2J");
    printf("\033[H");
    fflush(stdout);

    SnakeGame game;
    auto screen = ScreenInteractive::FitComponent();

    auto last_update = std::chrono::steady_clock::now();
    int update_interval = 150;

    auto component = Renderer([&] {
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last_update).count() >= update_interval) {
            game.update();
            last_update = now;
        }

        Elements rows;
        for (int y = 0; y < game.getHeight(); ++y) {
            Elements row;
            for (int x = 0; x < game.getWidth(); ++x) {
                Point p = {x, y};
                Element cell;

                if (p == game.getFood()) {
                    cell = text("●") | color(Color::Red);
                } else {
                    bool is_snake = false;
                    bool is_head = false;
                    const auto& snake = game.getSnake();
                    for (size_t i = 0; i < snake.size(); ++i) {
                        if (snake[i] == p) {
                            is_snake = true;
                            is_head = (i == 0);
                            break;
                        }
                    }

                    if (is_snake) {
                        if (is_head) {
                            cell = text("█") | color(Color::Green) | bold;
                        } else {
                            cell = text("█") | color(Color::Green);
                        }
                    } else {
                        cell = text("·") | color(Color::GrayDark);
                    }
                }
                row.push_back(cell);
            }
            rows.push_back(hbox(row));
        }

        auto game_board = vbox(rows) | border;

        auto status = hbox({
            text("Score: " + std::to_string(game.getScore())) | color(Color::Yellow) | bold,
            text(" | "),
            text(game.isPaused() ? "PAUSED" : "Playing") | color(game.isPaused() ? Color::OrangeRed1 : Color::Cyan)
        });

        Elements messages;
        if (game.isGameOver()) {
            messages.push_back(text("GAME OVER!") | color(Color::Red) | bold | center);
            messages.push_back(text("Press R to restart") | color(Color::GrayLight));
        } else if (game.isPaused()) {
            messages.push_back(text("Press P to continue") | color(Color::GrayLight));
        } else {
            messages.push_back(text("Arrow keys to move | P to pause | Q to quit") | color(Color::GrayLight));
        }

        return vbox({
            status,
            separator(),
            game_board,
            separator(),
            vbox(messages) | center,
        }) | center;
    });

    component |= CatchEvent([&](Event event) {
        if (event == Event::Character('q') || event == Event::Escape) {
            screen.Exit();
            return true;
        }

        if (game.isGameOver()) {
            if (event == Event::Character('r') || event == Event::Character('R')) {
                game.reset();
                last_update = std::chrono::steady_clock::now();
                return true;
            }
            return true;
        }

        if (event == Event::Character('p') || event == Event::Character('P')) {
            game.togglePause();
            return true;
        }

        if (game.isPaused()) return true;

        if (event == Event::ArrowUp) {
            game.setDirection(SnakeGame::Direction::UP);
            return true;
        }
        if (event == Event::ArrowDown) {
            game.setDirection(SnakeGame::Direction::DOWN);
            return true;
        }
        if (event == Event::ArrowLeft) {
            game.setDirection(SnakeGame::Direction::LEFT);
            return true;
        }
        if (event == Event::ArrowRight) {
            game.setDirection(SnakeGame::Direction::RIGHT);
            return true;
        }

        return false;
    });

    screen.Loop(component);

    return 0;
}
