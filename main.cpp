#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <cctype>
#include <cstdlib>

// Token types
enum TokenType {
    NUMBER,
    VARIABLE,
    OPERATOR,
    LPAREN,   // ( or [ or {
    RPAREN    // ) or ] or }
};

struct Token {
    TokenType type;
    std::string value;
};

// Check if char is an opening bracket
bool isOpenBracket(char c) {
    return c == '(' || c == '[' || c == '{';
}

// Check if char is a closing bracket
bool isCloseBracket(char c) {
    return c == ')' || c == ']' || c == '}';
}

// Get matching open bracket for a close bracket
char matchingOpen(char c) {
    if (c == ')') return '(';
    if (c == ']') return '[';
    if (c == '}') return '{';
    return '\0';
}

// Operator precedence
int precedence(const std::string& op) {
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Tokenize the input expression
std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;
    int i = 0;
    int n = expr.size();

    while (i < n) {
        // Skip whitespace
        if (isspace(expr[i])) {
            i++;
            continue;
        }

        // Number
        if (isdigit(expr[i])) {
            std::string num;
            while (i < n && isdigit(expr[i])) {
                num += expr[i++];
            }
            tokens.push_back({NUMBER, num});
        }
        // Variable (C++ identifier: starts with letter or _, followed by letters/digits/_)
        else if (isalpha(expr[i]) || expr[i] == '_') {
            std::string var;
            while (i < n && (isalnum(expr[i]) || expr[i] == '_')) {
                var += expr[i++];
            }
            tokens.push_back({VARIABLE, var});
        }
        // Operator
        else if (isOperator(expr[i])) {
            tokens.push_back({OPERATOR, std::string(1, expr[i])});
            i++;
        }
        // Opening bracket
        else if (isOpenBracket(expr[i])) {
            tokens.push_back({LPAREN, std::string(1, expr[i])});
            i++;
        }
        // Closing bracket
        else if (isCloseBracket(expr[i])) {
            tokens.push_back({RPAREN, std::string(1, expr[i])});
            i++;
        }
        else {
            std::cerr << "Syntax error: Unknown character '" << expr[i] << "'" << std::endl;
            exit(1);
        }
    }
    return tokens;
}

// Validate token sequence for basic syntax
void validateTokens(const std::vector<Token>& tokens) {
    if (tokens.empty()) {
        std::cerr << "Syntax error: Empty expression" << std::endl;
        exit(1);
    }

    // Check for consecutive operators or operands
    for (int i = 0; i < (int)tokens.size() - 1; i++) {
        TokenType cur = tokens[i].type;
        TokenType nxt = tokens[i+1].type;

        if (cur == OPERATOR && nxt == OPERATOR) {
            std::cerr << "Syntax error: Two consecutive operators: '"
                      << tokens[i].value << "' and '" << tokens[i+1].value << "'" << std::endl;
            exit(1);
        }
        if ((cur == NUMBER || cur == VARIABLE) && (nxt == NUMBER || nxt == VARIABLE)) {
            std::cerr << "Syntax error: Two consecutive operands: '"
                      << tokens[i].value << "' and '" << tokens[i+1].value << "'" << std::endl;
            exit(1);
        }
        if (cur == RPAREN && nxt == LPAREN) {
            std::cerr << "Syntax error: Missing operator between ')' and '('" << std::endl;
            exit(1);
        }
        if ((cur == NUMBER || cur == VARIABLE) && nxt == LPAREN) {
            std::cerr << "Syntax error: Missing operator before '('" << std::endl;
            exit(1);
        }
        if (cur == RPAREN && (nxt == NUMBER || nxt == VARIABLE)) {
            std::cerr << "Syntax error: Missing operator after ')'" << std::endl;
            exit(1);
        }
    }

    // First token must be operand or open bracket
    if (tokens.front().type == OPERATOR) {
        std::cerr << "Syntax error: Expression cannot start with operator '" << tokens.front().value << "'" << std::endl;
        exit(1);
    }
    // Last token must be operand or close bracket
    if (tokens.back().type == OPERATOR) {
        std::cerr << "Syntax error: Expression cannot end with operator '" << tokens.back().value << "'" << std::endl;
        exit(1);
    }
}

// Convert infix tokens to postfix (Shunting-Yard Algorithm)
std::vector<Token> infixToPostfix(const std::vector<Token>& tokens) {
    std::vector<Token> output;
    std::stack<Token> opStack;

    for (const Token& tok : tokens) {
        if (tok.type == NUMBER || tok.type == VARIABLE) {
            output.push_back(tok);
        }
        else if (tok.type == OPERATOR) {
            while (!opStack.empty() &&
                   opStack.top().type == OPERATOR &&
                   precedence(opStack.top().value) >= precedence(tok.value)) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            opStack.push(tok);
        }
        else if (tok.type == LPAREN) {
            opStack.push(tok);
        }
        else if (tok.type == RPAREN) {
            // Pop until matching open bracket
            bool matched = false;
            while (!opStack.empty()) {
                if (opStack.top().type == LPAREN) {
                    char openChar = opStack.top().value[0];
                    char closeChar = tok.value[0];
                    // Check bracket types match
                    if (openChar != matchingOpen(closeChar)) {
                        std::cerr << "Syntax error: Mismatched brackets '"
                                  << openChar << "' and '" << closeChar << "'" << std::endl;
                        exit(1);
                    }
                    opStack.pop();
                    matched = true;
                    break;
                }
                output.push_back(opStack.top());
                opStack.pop();
            }
            if (!matched) {
                std::cerr << "Syntax error: Unmatched closing bracket '" << tok.value << "'" << std::endl;
                exit(1);
            }
        }
    }

    while (!opStack.empty()) {
        if (opStack.top().type == LPAREN) {
            std::cerr << "Syntax error: Unmatched opening bracket '" << opStack.top().value << "'" << std::endl;
            exit(1);
        }
        output.push_back(opStack.top());
        opStack.pop();
    }

    return output;
}

// Collect unique variables from postfix expression
std::vector<std::string> collectVariables(const std::vector<Token>& postfix) {
    std::vector<std::string> vars;
    std::map<std::string, bool> seen;
    for (const Token& tok : postfix) {
        if (tok.type == VARIABLE && !seen[tok.value]) {
            vars.push_back(tok.value);
            seen[tok.value] = true;
        }
    }
    return vars;
}

// Evaluate the postfix expression
double evaluatePostfix(const std::vector<Token>& postfix, const std::map<std::string, double>& varValues) {
    std::stack<double> evalStack;

    for (const Token& tok : postfix) {
        if (tok.type == NUMBER) {
            evalStack.push(std::stod(tok.value));
        }
        else if (tok.type == VARIABLE) {
            if (varValues.find(tok.value) == varValues.end()) {
                std::cerr << "Runtime error: Variable '" << tok.value << "' has no value" << std::endl;
                exit(2);
            }
            evalStack.push(varValues.at(tok.value));
        }
        else if (tok.type == OPERATOR) {
            if (evalStack.size() < 2) {
                std::cerr << "Runtime error: Insufficient operands for operator '" << tok.value << "'" << std::endl;
                exit(2);
            }
            double b = evalStack.top(); evalStack.pop();
            double a = evalStack.top(); evalStack.pop();

            if (tok.value == "+") evalStack.push(a + b);
            else if (tok.value == "-") evalStack.push(a - b);
            else if (tok.value == "*") evalStack.push(a * b);
            else if (tok.value == "/") {
                if (b == 0) {
                    std::cerr << "Logical error: Division by zero" << std::endl;
                    exit(3);
                }
                evalStack.push(a / b);
            }
        }
    }

    if (evalStack.size() != 1) {
        std::cerr << "Runtime error: Invalid expression - too many operands" << std::endl;
        exit(2);
    }

    return evalStack.top();
}

int main() {
    std::string expr;
    std::getline(std::cin, expr);

    if (expr.empty()) {
        std::cerr << "Syntax error: Empty input" << std::endl;
        return 1;
    }

    // Step 1: Tokenize
    std::vector<Token> tokens = tokenize(expr);

    // Step 2: Validate
    validateTokens(tokens);

    // Step 3: Convert to Postfix
    std::vector<Token> postfix = infixToPostfix(tokens);

    // Step 4: Print postfix to stdout
    for (int i = 0; i < (int)postfix.size(); i++) {
        if (i > 0) std::cout << " ";
        std::cout << postfix[i].value;
    }
    std::cout << std::endl;

    // Step 5: Collect variables and prompt user (via stderr)
    std::vector<std::string> vars = collectVariables(postfix);
    std::map<std::string, double> varValues;

    for (const std::string& var : vars) {
        double val;
        std::cerr << "Enter value for " << var << ": ";
        if (!(std::cin >> val)) {
            std::cerr << "Runtime error: Invalid input for variable '" << var << "'" << std::endl;
            return 2;
        }
        varValues[var] = val;
    }

    // Step 6: Evaluate and print result
    double result = evaluatePostfix(postfix, varValues);

    // Print integer if result is whole number, else float
    if (result == (long long)result) {
        std::cout << (long long)result << std::endl;
    } else {
        std::cout << result << std::endl;
    }

    return 0;
}
