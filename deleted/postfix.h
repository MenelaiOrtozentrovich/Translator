#pragma once
#include "token.h"
#include <vector>
#include <string>

int priority(TokenType type);
bool is_operator(TokenType type);
std::vector<Token> tokenize(const std::string& expr);
std::vector<Token> to_postfix(const std::vector<Token>& tokens);
double calculate(const std::string& expr);
