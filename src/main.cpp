#include "calculator.hpp"

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <string>
#include <vector>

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

void PressButton(Calculator& calc, const std::string& label) {
    if (label == "C") {
        calc.clear();
    } else if (label == "+/-") {
        calc.toggleSign();
    } else if (label == "%") {
        calc.percent();
    } else if (label == "=") {
        calc.calculate();
    } else if (label.size() == 1) {
        calc.input(label[0]);
    }
}

ButtonOption MakeButtonOption(const std::string& label) {
    auto option = ButtonOption::Animated(Color::GrayDark, getButtonColor(label),
                                         getButtonColor(label), Color::Black);
    option.transform = [](const EntryState& state) {
        auto content = text(state.label) | center | bold |
                       size(WIDTH, EQUAL, 7) | size(HEIGHT, EQUAL, 3);
        auto button = content | borderRounded;

        if (state.focused) {
            button = button | inverted;
        }

        return button;
    };
    return option;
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
    
    std::vector<Component> rows;
    for (int i = 0; i < 5; ++i) {
        std::vector<Component> row_buttons;
        int start = i * 4;
        int end = (i == 4) ? start + 3 : start + 4;

        for (int j = start; j < end; ++j) {
            const std::string label = buttons[j];
            row_buttons.push_back(Button(label, [&, label] {
                PressButton(calc, label);
            }, MakeButtonOption(label)));
        }

        rows.push_back(Container::Horizontal(row_buttons));
    }

    auto button_grid = Container::Vertical(rows);

    auto component = Renderer(button_grid, [&] {
        auto display = text(calc.getDisplay()) 
            | align_right 
            | size(WIDTH, EQUAL, 38)
            | color(calc.hasError() ? Color::Red : Color::Cyan)
            | bold;
        auto result = text(calc.getResult()) 
            | dim 
            | align_right 
            | size(WIDTH, EQUAL, 38)
            | color(Color::GrayLight);
        
        auto display_area = vbox({result, display}) | size(HEIGHT, EQUAL, 2);
        
        auto calculator = vbox({
            text("CALCULATOR") | color(Color::Yellow) | bold | center,
            separator(),
            display_area,
            separator(),
            button_grid->Render(),
            separator(),
            text("Mouse click, Tab/Arrows + Enter, or keyboard input") | color(Color::GrayLight),
            text("Backspace deletes, C clears, Q/Esc quits") | color(Color::GrayLight),
        }) | borderRounded | size(WIDTH, EQUAL, 44);
        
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
        
        return false;
    });
    
    screen.Loop(component);
    
    return 0;
}
