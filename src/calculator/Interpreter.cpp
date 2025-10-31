#include "Interpreter.h"
#include <stack>
#include <stdexcept>
#include <algorithm>
#include <cmath>

double evaluateRPN(const std::vector<Token>& rpn,
                   const std::map<std::string, std::function<double(std::vector<double>)>>& funcMap,
                   const std::map<std::string, int>& funcArity) {
    std::stack<double> st;
    for(const auto& t : rpn) {
        if(t.type == TokenType::Number) st.push(t.value);
        else if(t.type == TokenType::Operator) {
            if(st.size()<2) throw std::runtime_error("Not enough operands");
            double b=st.top(); st.pop();
            double a=st.top(); st.pop();
            if(t.text=="+") st.push(a+b);
            else if(t.text=="-") st.push(a-b);
            else if(t.text=="*") st.push(a*b);
            else if(t.text=="/") {
                if(b==0) throw std::runtime_error("Division by zero");
                st.push(a/b);
            }
            else if(t.text=="^") {
                st.push(std::pow(a,b));
            }
            else throw std::runtime_error("Unknown operator: "+t.text);
        }
        else if(t.type == TokenType::Function) {
            auto it = funcMap.find(t.text);
            if(it==funcMap.end()) throw std::runtime_error("Unknown function: "+t.text);
            auto ait = funcArity.find(t.text);
            if (ait == funcArity.end()) throw std::runtime_error("Unknown function: "+t.text);
            int arity = ait->second;
            std::vector<double> args;
            for(int i=0;i<arity;i++) { 
                if(st.empty()) throw std::runtime_error("Not enough arguments for function: "+t.text);
                args.push_back(st.top()); st.pop();
            }
            std::reverse(args.begin(), args.end());
            double result = it->second(args);
            st.push(result);
        }
    }
    if(st.size()!=1) throw std::runtime_error("Invalid expression");
    return st.top();
}
