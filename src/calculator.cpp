#include "calculator.hpp"
#include <cmath>
#include <sstream>
#include <iomanip>

Calculator::Calculator() 
    : display_("0"), 
      result_(""), 
      current_num_(""), 
      operation_(0), 
      operand_(0.0), 
      error_(false),
      new_calculation_(true) {}

void Calculator::input(char c) {
    if (error_) {
        if (c == 'C') {
            clear();
        }
        return;
    }
    
    if (isDigit(c) || c == '.') {
        if (new_calculation_) {
            display_ = "";
            current_num_ = "";
            new_calculation_ = false;
        }
        
        if (c == '.') {
            if (current_num_.find('.') == std::string::npos) {
                if (current_num_.empty()) {
                    current_num_ = "0.";
                    display_ = "0.";
                } else {
                    current_num_ += '.';
                    display_ += '.';
                }
            }
        } else {
            current_num_ += c;
            display_ += c;
        }
    } else if (isOperator(c)) {
        if (!current_num_.empty()) {
            operand_ = stringToDouble(current_num_);
            operation_ = c;
            current_num_ = "";
            new_calculation_ = true;
            result_ = display_;
        } else if (operation_ != 0) {
            operation_ = c;
        }
    } else if (c == '=') {
        calculate();
    }
}

void Calculator::clear() {
    display_ = "0";
    result_ = "";
    current_num_ = "";
    operation_ = 0;
    operand_ = 0.0;
    error_ = false;
    new_calculation_ = true;
}

void Calculator::backspace() {
    if (error_) return;
    
    if (!display_.empty()) {
        display_.pop_back();
        if (!current_num_.empty()) {
            current_num_.pop_back();
        }
        if (display_.empty()) {
            display_ = "0";
        }
    }
}

void Calculator::toggleSign() {
    if (error_) return;

    if (current_num_.empty() || new_calculation_) {
        if (display_ == "0") return;
        current_num_ = display_;
        new_calculation_ = false;
    }

    if (current_num_ == "0" || current_num_ == "0.") return;

    if (!current_num_.empty() && current_num_.front() == '-') {
        current_num_.erase(0, 1);
    } else {
        current_num_.insert(0, 1, '-');
    }

    display_ = current_num_.empty() ? "0" : current_num_;
}

void Calculator::percent() {
    if (error_) return;

    if (current_num_.empty() || current_num_ == "-") {
        return;
    }

    double value = stringToDouble(current_num_) / 100.0;
    current_num_ = doubleToString(value);
    display_ = current_num_;
    new_calculation_ = false;
}

void Calculator::calculate() {
    if (operation_ == 0 || current_num_.empty() || current_num_ == "-") {
        return;
    }
    
    double num2 = stringToDouble(current_num_);
    double res = 0.0;
    
    switch (operation_) {
        case '+':
            res = operand_ + num2;
            break;
        case '-':
            res = operand_ - num2;
            break;
        case '*':
            res = operand_ * num2;
            break;
        case '/':
            if (num2 == 0) {
                display_ = "Error: Divide by zero";
                error_ = true;
                return;
            }
            res = operand_ / num2;
            break;
        default:
            return;
    }
    
    result_ = doubleToString(res);
    display_ = result_;
    current_num_ = result_;
    operation_ = 0;
    new_calculation_ = true;
    
    if (std::isnan(res) || std::isinf(res)) {
        display_ = "Error";
        error_ = true;
    }
}

std::string Calculator::getDisplay() const {
    return display_;
}

std::string Calculator::getResult() const {
    return result_;
}

bool Calculator::hasError() const {
    return error_;
}

double Calculator::stringToDouble(const std::string& s) const {
    try {
        return std::stod(s);
    } catch (...) {
        return 0.0;
    }
}

std::string Calculator::doubleToString(double d) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(10) << d;
    std::string s = oss.str();
    
    s.erase(s.find_last_not_of('0') + 1, std::string::npos);
    if (s.back() == '.') {
        s.pop_back();
    }
    
    return s;
}

bool Calculator::isOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool Calculator::isDigit(char c) const {
    return c >= '0' && c <= '9';
}
