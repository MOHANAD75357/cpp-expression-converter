#include <cmath>
#include <iostream>
#include "expression.h"

using namespace expression;
int passed = 0, failed = 0;

void check(bool ok, const std::string& name) {
    ok ? ++passed : ++failed;
    if (!ok) std::cout << "FAILED: " << name << "\n";
}
void value(const std::string& infix, double expected) {
    try { check(std::fabs(evaluatePostfix(infixToPostfix(infix)) - expected) < 1e-9, infix); }
    catch (const std::exception& e) { check(false, infix + " threw " + e.what()); }
}
void rejects(const std::string& infix) {
    try { evaluatePostfix(infixToPostfix(infix)); check(false, "should reject: " + infix); }
    catch (const std::exception&) { check(true, infix); }
}

int main() {
    value("3 + 4 * 2", 11);
    value("( 3 + 4 ) * 2", 14);
    value("(3+4)*2", 14);
    value("10 / 4 - 1", 1.5);
    value("8 - 3 - 2", 3);
    value("2 ^ 3 ^ 2", 512);
    value("-3 + 5", 2);
    value("-2 ^ 2", -4);
    value("2 ^ -1", 0.5);
    value("4 * -(1 + 2)", -12);
    value("1 / 3 * 3", 1);
    value("0.5 + .25", 0.75);
    for (const char* bad : {"", "1 +", "( 1 + 2", "1 + 2 )", "1 2", "* 3", "()", "1 / 0", "2 $ 3", "1.2.3", "(0 - 8) ^ 0.5"}) rejects(bad);

    check(infixToPostfix("( 3 + 4 ) * 2") == "3 4 + 2 *", "postfix text");
    check(postfixToInfix("5 1 2 + 4 * + 3 -") == "((5 + ((1 + 2) * 4)) - 3)", "infix text");
    check(evaluatePostfix("5 1 2 + 4 * + 3 -") == 14, "postfix value");
    check(evaluatePostfix("-3 5 +") == 2, "negative number in postfix");
    try { postfixToInfix("1 2"); check(false, "extra value"); } catch (const std::exception&) { check(true, ""); }

    std::cout << passed << " passed, " << failed << " failed\n";
    return failed != 0;
}
