#include "calculator.hpp"
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>

using namespace ftxui;

void ClearScreen() {
    printf("\033[2J");
    printf("\033[H");
    fflush(stdout);
}

Color getButtonColor(const std::string& label) {
    if (label == "C") return Color::Red;
    if (label == "+" || label == "-" || label == "*" || label == "/") return Color(255, 140, 0);
    if (label == "=") return Color(0, 180, 0);
    if (label == "+/-" || label == "%") return Color::Blue;
    return Color::White;
}

int main() {
    ClearScreen();
    
    Calculator calc;
    auto screen = ScreenInteractive::FitComponent();
    
    const std::vector<std::string> buttons = {
        "C", "+/-", "%", "/",
        "7", "8", "9", "*",
        "4", "5", "6", "-",
        "1", "2", "3", "+",
        "0", ".", "=",
    };
    
    int selected_button = -1;
    
    auto component = Renderer([&] {
        Elements button_rows;
        
        for (int i = 0; i < 5; ++i) {
            Elements buttons_in_row;
            int start = i * 4;
            int end = (i == 4) ? start + 3 : start + 4;
            
            for (int j = start; j < end; ++j) {
                const std::string& label = buttons[j];
                bool is_selected = (selected_button == j);
                
                std::string button_text = " " + label + " ";
                while (button_text.size() < 6) button_text += " ";
                
                Element button = text(button_text) | color(getButtonColor(label));
                if (is_selected) {
                    button = button | inverted | bold;
                }
                
                buttons_in_row.push_back(button);
            }
            
            button_rows.push_back(hbox(buttons_in_row));
        }
        
        auto button_grid = vbox(button_rows);
        
        auto display = text(calc.getDisplay()) 
            | align_right 
            | size(WIDTH, EQUAL, 36)
            | color(calc.hasError() ? Color::Red : Color::Cyan)
            | bold;
        auto result = text(calc.getResult()) 
            | dim 
            | align_right 
            | size(WIDTH, EQUAL, 36)
            | color(Color::GrayLight);
        
        auto display_area = vbox({result, display}) | size(HEIGHT, EQUAL, 2);
        
        auto calculator = vbox({
            text("========================") | color(Color::Yellow),
            text("|     CALCULATOR       |") | color(Color::Yellow) | bold,
            text("========================") | color(Color::Yellow),
            display_area,
            text("========================") | color(Color::Yellow),
            button_grid,
            text("========================") | color(Color::Yellow),
            text("Keys: 0-9, +-*/, C, Enter") | color(Color::GrayLight),
            text("Press Q to quit") | color(Color::GrayLight),
        });
        
        return calculator | center;
    });
    
    component |= CatchEvent([&](Event event) {
        if (event == Event::Character('q') || event == Event::Escape) {
            screen.Exit();
            return true;
        }
        
        if (event.is_character()) {
            std::string c = event.character();
            if (c.size() == 1) {
                char ch = c[0];
                if ((ch >= '0' && ch <= '9') || ch == '.') {
                    calc.input(ch);
                    return true;
                } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
                    calc.input(ch);
                    return true;
                } else if (ch == '=') {
                    calc.calculate();
                    return true;
                }
            }
        }
        
        if (event == Event::Return) {
            calc.calculate();
            return true;
        }
        
        if (event == Event::Backspace) {
            calc.backspace();
            return true;
        }
        
        if (event == Event::Character('c') || event == Event::Character('C')) {
            calc.clear();
            return true;
        }
        
        if (event == Event::ArrowLeft) {
            if (selected_button >= 0) {
                int col = selected_button % 4;
                if (col > 0) selected_button--;
            }
            return true;
        }
        
        if (event == Event::ArrowRight) {
            if (selected_button >= 0) {
                int row = selected_button / 4;
                int col = selected_button % 4;
                int max_col = (row == 4) ? 2 : 3;
                if (col < max_col) selected_button++;
            }
            return true;
        }
        
        if (event == Event::ArrowUp) {
            if (selected_button > 3) {
                selected_button -= 4;
            }
            return true;
        }
        
        if (event == Event::ArrowDown) {
            if (selected_button < 15) {
                int new_button = selected_button + 4;
                if (new_button < (int)buttons.size()) {
                    selected_button = new_button;
                }
            }
            return true;
        }
        
        if (event == Event::Tab) {
            if (selected_button < 0) {
                selected_button = 0;
            } else {
                selected_button = (selected_button + 1) % buttons.size();
            }
            return true;
        }
        
        return false;
    });
    
    screen.Loop(component);
    
    return 0;
}