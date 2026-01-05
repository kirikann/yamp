#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <fstream>
#include "Token.h"
#include "HashTable.h"

class HashTable;

class Lexer {
private:
    std::ifstream& inputFile;
    char currentChar;
    int currentPosition;
    std::string currentLine;
    int currentLineNumber;
    HashTable& tokenTable;
    Token recognizeIdentifier();
    Token recognizeNumber();
    Token recognizeOperator();
    void advance();
    void skipWhitespaceAndComments();
    bool isLetter(char c);
    bool isDigit(char c);
    bool isAlphaNumeric(char c);

public:
    Lexer(std::ifstream& input, HashTable& table);
    ~Lexer();
    Token getNextToken();
};

#endif