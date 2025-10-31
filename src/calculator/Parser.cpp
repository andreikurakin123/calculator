#include "Parser.h"
#include <cctype>
#include <stack>
#include <stdexcept>
#include <algorithm>

std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;
    size_t i = 0;
    while (i < expr.size()) {
        if (isspace(expr[i])) { i++; continue; }
        // Поддержка унарного минуса перед числом: -123 или -0.5
        bool canBeUnary = tokens.empty() ||
                          tokens.back().type == TokenType::Operator ||
                          tokens.back().type == TokenType::LParen   ||
                          tokens.back().type == TokenType::Comma;
        if ((expr[i] == '-' && canBeUnary && i + 1 < expr.size() && (isdigit(expr[i+1]) || expr[i+1]=='.')) ||
            isdigit(expr[i]) || expr[i] == '.') {
            size_t start = i;
            if (expr[i] == '-') i++; // захватываем знак
            while (i < expr.size() && (isdigit(expr[i]) || expr[i] == '.')) i++;
            std::string numStr = expr.substr(start, i - start);
            tokens.push_back({TokenType::Number, numStr, std::stod(numStr)});
        } else if (isalpha(expr[i])) {
            size_t start = i;
            while (i < expr.size() && isalpha(expr[i])) i++;
            tokens.push_back({TokenType::Function, expr.substr(start, i-start)});
        } else if (expr[i] == '(') { tokens.push_back({TokenType::LParen,"("}); i++; }
        else if (expr[i] == ')') { tokens.push_back({TokenType::RParen,")"}); i++; }
        else if (expr[i] == ',') { tokens.push_back({TokenType::Comma,","}); i++; }
        else { tokens.push_back({TokenType::Operator, std::string(1, expr[i])}); i++; }
    }
    return tokens;
}

int precedence(const std::string& op) {
    if(op == "+" || op == "-") return 1;
    if(op == "*" || op == "/") return 2;
    if(op == "^") return 3; // степень
    return 0;
}

std::vector<Token> toRPN(const std::vector<Token>& tokens, const std::map<std::string,int>& funcArity) {
    std::vector<Token> output;
    std::stack<Token> st;
    for(const auto& t : tokens) {
        if(t.type == TokenType::Number) output.push_back(t);
        else if(t.type == TokenType::Function) st.push(t);
        else if(t.type == TokenType::Operator) {
            // '^' — правоассоциативный: для него используем '>' вместо '>='
            bool rightAssoc = (t.text == "^");
            while(!st.empty() && ((st.top().type==TokenType::Function) ||
                   (st.top().type==TokenType::Operator && (
                        precedence(st.top().text) > precedence(t.text) ||
                        (!rightAssoc && precedence(st.top().text) == precedence(t.text))
                   )))) {
                output.push_back(st.top()); st.pop();
            }
            st.push(t);
        } else if(t.type == TokenType::LParen) st.push(t);
        else if(t.type == TokenType::Comma) {
            // Выбрасываем операторы до ближайшей открывающей скобки
            while(!st.empty() && st.top().type != TokenType::LParen) {
                output.push_back(st.top()); st.pop();
            }
            if(st.empty()) throw std::runtime_error("Misplaced comma or mismatched parentheses");
        }
        else if(t.type == TokenType::RParen) {
            while(!st.empty() && st.top().type != TokenType::LParen) {
                output.push_back(st.top()); st.pop();
            }
            if(st.empty()) throw std::runtime_error("Mismatched parentheses");
            st.pop();
            if(!st.empty() && st.top().type == TokenType::Function) { output.push_back(st.top()); st.pop(); }
        }
    }
    while(!st.empty()) {
        if(st.top().type==TokenType::LParen || st.top().type==TokenType::RParen)
            throw std::runtime_error("Mismatched parentheses");
        output.push_back(st.top()); st.pop();
    }
    return output;
}
