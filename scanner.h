#ifndef SCANNER_H
#define SCANNER_H
#include "Token.h"
#include <fstream>

class Scanner {
private:
    std::ifstream& input;
    int line;
    char currentChar;
    bool isEof;
    void advance();
    char peek();
    void skipWhitespace();
    bool isAlpha(char c);
    bool isDigit(char c);
    bool isAlphaNumeric(char c);

public:
    Scanner(std::ifstream& in);
    Token getNextToken();
};

#endif