// Converts arithmetic expressions between infix and postfix and evaluates them.
#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <cctype>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Stack built from a linked list (last in, first out).
template <typename T>
class Stack {
    struct Node {
        T data;
        Node* next;
    };
    Node* head = nullptr;

public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack() {
        while (!empty()) pop();
    }

    void push(const T& value) { head = new Node{value, head}; }

    T pop() {
        if (!head) throw std::invalid_argument("missing a number or operator");
        T value = head->data;
        Node* old = head;
        head = head->next;
        delete old;
        return value;
    }

    const T& peek() const {
        if (!head) throw std::invalid_argument("missing a number or operator");
        return head->data;
    }

    bool empty() const { return head == nullptr; }
};

namespace expression {

// "~" stands for a minus sign in front of a value, as in -3.
const std::string NEGATE = "~";

inline int precedence(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == NEGATE) return 3;
    if (op == "^") return 4;
    return 0;
}

inline bool isOperator(const std::string& token) { return precedence(token) > 0; }

inline bool isNumber(const std::string& token) {
    try {
        std::size_t used = 0;
        std::stod(token, &used);
        char last = token[token.size() - 1];
        return used == token.size() && (std::isdigit(static_cast<unsigned char>(last)) || last == '.');
    } catch (const std::exception&) {
        return false;
    }
}

// Splits infix text into tokens. Spaces are optional.
inline std::vector<std::string> tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < text.size()) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        if (std::isspace(c)) {
            ++i;
        } else if (std::isdigit(c) || c == '.') {
            std::size_t start = i;
            while (i < text.size() && (std::isdigit(static_cast<unsigned char>(text[i])) || text[i] == '.')) ++i;
            std::string number = text.substr(start, i - start);
            if (!isNumber(number)) throw std::invalid_argument("not a valid number: " + number);
            tokens.push_back(number);
        } else if (std::string("+-*/^()").find(text[i]) != std::string::npos) {
            tokens.push_back(std::string(1, text[i]));
            ++i;
        } else {
            throw std::invalid_argument(std::string("unexpected character: ") + text[i]);
        }
    }
    return tokens;
}

// Shunting-yard conversion. "^" groups from the right, the others from the left.
inline std::string infixToPostfix(const std::string& infix) {
    Stack<std::string> operators;
    std::string output;
    bool needValue = true;  // true when the next token should be a number or "("

    auto emit = [&output](const std::string& token) {
        if (!output.empty()) output += " ";
        output += token;
    };

    for (const std::string& token : tokenize(infix)) {
        if (isNumber(token)) {
            if (!needValue) throw std::invalid_argument("missing an operator before " + token);
            emit(token);
            needValue = false;
        } else if (token == "(") {
            if (!needValue) throw std::invalid_argument("missing an operator before (");
            operators.push(token);
        } else if (token == ")") {
            if (needValue) throw std::invalid_argument("missing a number before )");
            while (!operators.empty() && operators.peek() != "(") emit(operators.pop());
            if (operators.empty()) throw std::invalid_argument("unmatched )");
            operators.pop();
        } else if (needValue) {
            if (token != "-") throw std::invalid_argument("missing a number before " + token);
            operators.push(NEGATE);
        } else {
            while (!operators.empty() && (precedence(operators.peek()) > precedence(token) ||
                                          (precedence(operators.peek()) == precedence(token) && token != "^")))
                emit(operators.pop());
            operators.push(token);
            needValue = true;
        }
    }
    if (needValue) throw std::invalid_argument("the expression is incomplete");
    while (!operators.empty()) {
        std::string op = operators.pop();
        if (op == "(") throw std::invalid_argument("unmatched (");
        emit(op);
    }
    return output;
}

// Turns space-separated postfix into infix with brackets around every step.
inline std::string postfixToInfix(const std::string& postfix) {
    Stack<std::string> values;
    std::istringstream in(postfix);
    std::string token;
    while (in >> token) {
        if (token == NEGATE) {
            values.push("(-" + values.pop() + ")");
        } else if (isOperator(token)) {
            std::string right = values.pop(), left = values.pop();
            values.push("(" + left + " " + token + " " + right + ")");
        } else if (isNumber(token)) {
            values.push(token);
        } else {
            throw std::invalid_argument("unexpected token: " + token);
        }
    }
    std::string result = values.pop();
    if (!values.empty()) throw std::invalid_argument("missing an operator");
    return result;
}

inline double evaluatePostfix(const std::string& postfix) {
    Stack<double> values;
    std::istringstream in(postfix);
    std::string token;
    while (in >> token) {
        if (token == NEGATE) {
            values.push(-values.pop());
        } else if (isOperator(token)) {
            double b = values.pop(), a = values.pop();
            if (token == "/" && b == 0) throw std::domain_error("division by zero");
            double result = token == "+" ? a + b : token == "-" ? a - b : token == "*" ? a * b
                          : token == "/" ? a / b : std::pow(a, b);
            if (!std::isfinite(result)) throw std::domain_error("the result is not a real, finite number");
            values.push(result);
        } else if (isNumber(token)) {
            values.push(std::stod(token));
        } else {
            throw std::invalid_argument("unexpected token: " + token);
        }
    }
    double result = values.pop();
    if (!values.empty()) throw std::invalid_argument("missing an operator");
    return result;
}

}  // namespace expression

#endif
