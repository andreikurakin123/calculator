#pragma once
#include <string>
#include <vector>
#include <map>

enum class TokenType { Number, Operator, Function, LParen, RParen, Comma };

struct Token {
    TokenType type;
    std::string text;
    double value = 0;
};

std::vector<Token> tokenize(const std::string& expr);
std::vector<Token> toRPN(const std::vector<Token>& tokens, 
                         const std::map<std::string,int>& funcArity,
                         const std::map<std::string,int>& precedences);
