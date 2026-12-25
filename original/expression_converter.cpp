#include <iostream>
#include <cctype>
#include <sstream>
#include <cmath>

using namespace std;

// Node structure for a stack implemented using a linked list
struct Node {
    string data; // Stores the value of the node
    Node* next;  // Pointer to the next node in the stack
    Node(string d) : data(d), next(nullptr) {} // Constructor to initialize node
};

// Stack class implementing basic stack operations (LIFO)
class Stack {
    Node* top = nullptr; // Pointer to the top of the stack
public:
    // Push a new element onto the stack
    void push(string x) {
        Node* n = new Node(x);
        n->next = top;
        top = n;
    }

    // Pop an element from the stack and return its value
    string pop() {
        if (!top) return ""; // Return empty string if stack is empty
        string d = top->data;
        Node* t = top;
        top = top->next;
        delete t; // Free the memory
        return d;
    }

    // Get the top element without removing it
    string peek() {
        return top ? top->data : "";
    }

    // Check if the stack is empty
    bool empty() {
        return !top;
    }
};

// Expression class to handle infix-postfix conversion, evaluation, etc.
class Expression {
    string infix, postfix;

    // Returns precedence of operators (higher number means higher precedence)
    int precedence(char op) {
        return (op == '+' || op == '-') ? 1 :
               (op == '*' || op == '/') ? 2 :
               (op == '^') ? 3 : 0;
    }

    // Checks if a character is an operator
    bool isOperator(char c) {
        return precedence(c) > 0;
    }

public:
    // Constructor: takes input expression and direction (1 for infix, else postfix)
    Expression(string input, int dir) {
        dir == 1 ? infix = input : postfix = input;
    }

    // Converts infix expression to postfix
    string inToPost() {
        Stack s;
        stringstream out;
        
        for (istringstream in(infix); in >> ws, !in.eof(); ) {
            string token;
            in >> token;

            // If the token is a number, append it to output
            if (isdigit(token[0])) 
                out << token << " ";
            
            // If it's an opening parenthesis, push it onto the stack
            else if (token == "(") 
                s.push(token);
            
            // If it's a closing parenthesis, pop everything until '('
            else if (token == ")") {
                while (!s.empty() && s.peek() != "(")
                    out << s.pop() << " ";
                s.pop(); // Remove '(' from the stack
            }
            
            // If it's an operator, pop elements based on precedence
            else {
                while (!s.empty() && precedence(s.peek()[0]) >= precedence(token[0])) 
                    out << s.pop() << " ";
                s.push(token);
            }
        }

        // Pop any remaining operators in the stack
        while (!s.empty()) 
            out << s.pop() << " ";

        return postfix = out.str();
    }

    // Converts postfix expression to infix
    string postToIn() {
        Stack s;

        for (istringstream in(postfix); in >> ws, !in.eof(); ) {
            string token;
            in >> token;

            // If it's a number, push it onto the stack
            if (isdigit(token[0])) 
                s.push(token);
            
            // If it's an operator, pop two operands and form an infix expression
            else {
                string b = s.pop(), a = s.pop();
                s.push("(" + a + " " + token + " " + b + ")");
            }
        }

        // Return the final infix expression
        return infix = s.pop();
    }

    // Evaluates a postfix expression
    double evaluate() {
        Stack s;

        for (istringstream in(postfix); in >> ws, !in.eof(); ) {
            string token;
            in >> token;

            // If it's a number, push it onto the stack
            if (isdigit(token[0])) 
                s.push(token);
            
            // If it's an operator, pop two operands, perform the operation, and push the result
            else {
                double b = stod(s.pop()), a = stod(s.pop());
                s.push(to_string(
                    token == "+" ? a + b :
                    token == "-" ? a - b :
                    token == "*" ? a * b :
                    token == "/" ? a / b :
                    pow(a, b)  // Exponentiation
                ));
            }
        }

        // Return the final computed result
        return stod(s.pop());
    }
};

// Main function
int main() {
    int choice;
    string expr;

    // Ask user for conversion choice
    cout << "1. Infix to Postfix & Evaluate\n";
    cout << "2. Postfix to Infix & Evaluate\n";
    cout << "Enter choice: ";
    cin >> choice;
    
    cin.ignore(); // Ignore any remaining newline characters

    // Ask for expression input
    cout << "Enter expression (space between numbers & operators): ";
    getline(cin, expr);

    // Create an Expression object based on user choice
    Expression exp(expr, choice);

    // Convert and evaluate based on user selection
    if (choice == 1)
        cout << "Postfix: " << exp.inToPost() << "\nEvaluation: " << exp.evaluate() << endl;
    else
        cout << "Infix: " << exp.postToIn() << "\nEvaluation: " << exp.evaluate() << endl;

    return 0;
}
