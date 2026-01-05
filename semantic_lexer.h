#ifndef SEMANTIC_LEXER_H
#define SEMANTIC_LEXER_H

#include "semantic_token.h"
#include <fstream>
#include <string>

class SemanticLexer {
private:
    std::ifstream inputFile;
    std::string currentLine;
    int lineNumber;
    size_t position;
    bool endOfFile;
    char getNextChar();
    void skipWhitespace();
    SemanticToken parseNumber();
    SemanticToken parseIdentifierOrKeyword();
    SemanticToken parseSingleCharToken(char c);

public:
    SemanticLexer(const std::string& filename);
    ~SemanticLexer();

    SemanticToken getNextToken();
    bool hasMoreTokens() const { return !endOfFile; }
    int getLineNumber() const { return lineNumber; }
};

#endif