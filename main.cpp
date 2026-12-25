#include <iomanip>
#include <iostream>
#include <string>
#include "expression.h"

int main() {
    std::cout << "1. Infix to postfix\n2. Postfix to infix\nChoice: ";
    std::string choice, text;
    std::getline(std::cin, choice);
    if (choice != "1" && choice != "2") {
        std::cerr << "Please enter 1 or 2.\n";
        return 1;
    }
    std::cout << "Expression: ";
    std::getline(std::cin, text);

    try {
        std::string postfix = choice == "1" ? expression::infixToPostfix(text) : text;
        std::string converted = choice == "1" ? postfix : expression::postfixToInfix(text);
        double answer = expression::evaluatePostfix(postfix);
        std::cout << (choice == "1" ? "Postfix: " : "Infix: ") << converted << "\n"
                  << "Answer: " << std::setprecision(12) << answer << "\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
