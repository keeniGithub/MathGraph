#ifndef EXPRESSION_PARSER_HPP
#define EXPRESSION_PARSER_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

struct ExprNode {
    enum Type { Number, Variable, Unary, Binary, Function } type;

    double value = 0.0;
    char op = 0;
    std::string name;
    std::shared_ptr<ExprNode> left;
    std::shared_ptr<ExprNode> right;

    explicit ExprNode(double number) : type(Number), value(number) {}
    explicit ExprNode(Type node_type) : type(node_type) {}

    double eval(double x) const {
        switch (type) {
            case Number:
                return value;
            case Variable:
                return x;
            case Unary: {
                double v = left->eval(x);
                return op == '-' ? -v : v;
            }
            case Binary: {
                double a = left->eval(x);
                double b = right->eval(x);
                switch (op) {
                    case '+': return a + b;
                    case '-': return a - b;
                    case '*': return a * b;
                    case '/': return a / b;
                    case '^': return std::pow(a, b);
                }
                break;
            }
            case Function: {
                double v = left->eval(x);
                if (name == "sin") return std::sin(v);
                if (name == "cos") return std::cos(v);
                if (name == "tan") return std::tan(v);
                if (name == "sqrt") return std::sqrt(v);
                if (name == "abs") return std::fabs(v);
                if (name == "log" || name == "ln") return std::log(v);
                if (name == "exp") return std::exp(v);
                break;
            }
        }

        return std::numeric_limits<double>::quiet_NaN();
    }
};

class ExpressionParser {
    const std::string& input;
    size_t pos = 0;

    void skip_spaces() {
        while (pos < input.size() && std::isspace(static_cast<unsigned char>(input[pos]))) {
            ++pos;
        }
    }

    bool match(char expected) {
        skip_spaces();
        if (pos < input.size() && input[pos] == expected) {
            ++pos;
            return true;
        }
        return false;
    }

    char peek() {
        skip_spaces();
        return pos < input.size() ? input[pos] : '\0';
    }

    std::shared_ptr<ExprNode> parse_expression() {
        auto node = parse_term();

        while (true) {
            if (match('+')) {
                auto next = std::make_shared<ExprNode>(ExprNode::Binary);
                next->op = '+';
                next->left = node;
                next->right = parse_term();
                node = next;
            } else if (match('-')) {
                auto next = std::make_shared<ExprNode>(ExprNode::Binary);
                next->op = '-';
                next->left = node;
                next->right = parse_term();
                node = next;
            } else {
                return node;
            }
        }
    }

    std::shared_ptr<ExprNode> parse_term() {
        auto node = parse_power();

        while (true) {
            if (match('*')) {
                auto next = std::make_shared<ExprNode>(ExprNode::Binary);
                next->op = '*';
                next->left = node;
                next->right = parse_power();
                node = next;
            } else if (match('/')) {
                auto next = std::make_shared<ExprNode>(ExprNode::Binary);
                next->op = '/';
                next->left = node;
                next->right = parse_power();
                node = next;
            } else {
                return node;
            }
        }
    }

    std::shared_ptr<ExprNode> parse_power() {
        auto node = parse_unary();

        if (match('^')) {
            auto next = std::make_shared<ExprNode>(ExprNode::Binary);
            next->op = '^';
            next->left = node;
            next->right = parse_power();
            node = next;
        }

        return node;
    }

    std::shared_ptr<ExprNode> parse_unary() {
        if (match('+')) {
            auto node = std::make_shared<ExprNode>(ExprNode::Unary);
            node->op = '+';
            node->left = parse_unary();
            return node;
        }

        if (match('-')) {
            auto node = std::make_shared<ExprNode>(ExprNode::Unary);
            node->op = '-';
            node->left = parse_unary();
            return node;
        }

        return parse_primary();
    }

    std::shared_ptr<ExprNode> parse_primary() {
        skip_spaces();

        if (match('(')) {
            auto node = parse_expression();
            if (!match(')')) {
                throw std::runtime_error("missing closing parenthesis");
            }
            return node;
        }

        if (std::isdigit(static_cast<unsigned char>(peek())) || peek() == '.') {
            size_t start = pos;
            bool has_digit = false;
            bool has_dot = false;

            while (pos < input.size() &&
                   (std::isdigit(static_cast<unsigned char>(input[pos])) || input[pos] == '.')) {
                if (input[pos] == '.') {
                    if (has_dot) {
                        throw std::runtime_error("invalid number");
                    }
                    has_dot = true;
                }
                has_digit = has_digit || std::isdigit(static_cast<unsigned char>(input[pos]));
                ++pos;
            }

            if (pos < input.size() && (input[pos] == 'e' || input[pos] == 'E')) {
                ++pos;
                if (pos < input.size() && (input[pos] == '+' || input[pos] == '-')) {
                    ++pos;
                }
                bool has_exponent_digit = false;
                while (pos < input.size() && std::isdigit(static_cast<unsigned char>(input[pos]))) {
                    has_exponent_digit = true;
                    ++pos;
                }
                if (!has_exponent_digit) {
                    throw std::runtime_error("invalid exponent");
                }
            }

            if (!has_digit) {
                throw std::runtime_error("expected number");
            }

            return std::make_shared<ExprNode>(std::stod(input.substr(start, pos - start)));
        }

        if (std::isalpha(static_cast<unsigned char>(peek()))) {
            size_t start = pos;
            while (pos < input.size() && std::isalpha(static_cast<unsigned char>(input[pos]))) {
                ++pos;
            }

            std::string name = input.substr(start, pos - start);
            std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });

            if (name == "x") {
                return std::make_shared<ExprNode>(ExprNode::Variable);
            }
            if (name == "pi") {
                return std::make_shared<ExprNode>(std::acos(-1.0));
            }
            if (name == "e") {
                return std::make_shared<ExprNode>(std::exp(1.0));
            }

            if (!match('(')) {
                throw std::runtime_error("function call expected");
            }

            auto arg = parse_expression();
            if (!match(')')) {
                throw std::runtime_error("missing closing parenthesis");
            }

            if (name != "sin" && name != "cos" && name != "tan" && name != "sqrt" &&
                name != "abs" && name != "log" && name != "ln" && name != "exp") {
                throw std::runtime_error("unknown function");
            }

            auto node = std::make_shared<ExprNode>(ExprNode::Function);
            node->name = name;
            node->left = arg;
            return node;
        }

        throw std::runtime_error("expected expression");
    }

public:
    explicit ExpressionParser(const std::string& source) : input(source) {}

    std::shared_ptr<ExprNode> parse() {
        auto node = parse_expression();
        skip_spaces();
        if (pos != input.size()) {
            throw std::runtime_error("unexpected text");
        }
        return node;
    }
};

#endif
