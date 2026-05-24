#pragma once

#include <string>

class Calculator {
public:
    Calculator();
    
    void input(char c);
    void clear();
    void backspace();
    void calculate();
    void toggleSign();
    void percent();
    
    std::string getDisplay() const;
    std::string getResult() const;
    bool hasError() const;

private:
    std::string display_;
    std::string result_;
    std::string current_num_;
    char operation_;
    double operand_;
    bool error_;
    bool new_calculation_;
    
    double stringToDouble(const std::string& s) const;
    std::string doubleToString(double d) const;
    bool isOperator(char c) const;
    bool isDigit(char c) const;
};
