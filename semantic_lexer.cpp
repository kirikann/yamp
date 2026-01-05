#include "semantic_lexer.h"
#include <algorithm>

SemanticLexer::SemanticLexer(const std::string& filename)
    : lineNumber(0), position(0), endOfFile(false) {
    inputFile.open(filename);
    if (!inputFile.is_open()) {
        endOfFile = true;
    }
    else {
        std::getline(inputFile, currentLine);
        lineNumber = 1;
    }
}

SemanticLexer::~SemanticLexer() {
    if (inputFile.is_open()) {
        inputFile.close();
    }
}

char SemanticLexer::getNextChar() {
    if (position >= currentLine.size()) {
        if (std::getline(inputFile, currentLine)) {
            lineNumber++;
            position = 0;
            return '\n';
        }
        else {
            endOfFile = true;
            return '\0';
        }
    }
    return currentLine[position++];
}

void SemanticLexer::skipWhitespace() {
    while (!endOfFile) {
        if (position >= currentLine.size()) {
            if (!std::getline(inputFile, currentLine)) {
                endOfFile = true;
                return;
            }
            lineNumber++;
            position = 0;
        }

        if (position < currentLine.size() &&
            std::isspace(static_cast<unsigned char>(currentLine[position]))) {
            position++;
        }
        else {
            break;
        }
    }
}

SemanticToken SemanticLexer::parseNumber() {
    std::string numStr;
    bool isFloat = false;
    bool hasDigit = false;

    while (!endOfFile && position < currentLine.size()) {
        char c = currentLine[position];
        if (std::isdigit(static_cast<unsigned char>(c))) {
            numStr += c;
            hasDigit = true;
            position++;
        }
        else if (c == '.' && !isFloat) {
            numStr += c;
            isFloat = true;
            position++;
        }
        else {
            break;
        }
    }

    if (!hasDigit) {
        return SemanticToken(SemanticTokenType::ERROR, numStr, lineNumber);
    }
    if (numStr.size() > 1 && numStr[0] == '0' && !isFloat) {
        return SemanticToken(SemanticTokenType::ERROR, numStr, lineNumber);
    }
    if (numStr.size() > 2 && numStr[0] == '0' && numStr[1] == '0') {
        return SemanticToken(SemanticTokenType::ERROR, numStr, lineNumber);
    }
    return SemanticToken(isFloat ? SemanticTokenType::FLOAT_NUM : SemanticTokenType::INT_NUM,
        numStr, lineNumber);
}

SemanticToken SemanticLexer::parseIdentifierOrKeyword() {
    std::string ident;

    while (!endOfFile && position < currentLine.size()) {
        char c = currentLine[position];
        if (std::isalpha(static_cast<unsigned char>(c)) ||
            std::isdigit(static_cast<unsigned char>(c)) || c == '_') {
            ident += c;
            position++;
        }
        else {
            break;
        }
    }

    std::string lowerIdent = ident;
    std::transform(lowerIdent.begin(), lowerIdent.end(), lowerIdent.begin(), ::tolower);

    if (lowerIdent == "int") return SemanticToken(SemanticTokenType::INT, ident, lineNumber);
    if (lowerIdent == "float") return SemanticToken(SemanticTokenType::FLOAT, ident, lineNumber);
    if (lowerIdent == "return") return SemanticToken(SemanticTokenType::RETURN, ident, lineNumber);
    if (lowerIdent == "program") return SemanticToken(SemanticTokenType::PROGRAM, ident, lineNumber);
    if (lowerIdent == "end") return SemanticToken(SemanticTokenType::END, ident, lineNumber);
    if (lowerIdent == "itof") return SemanticToken(SemanticTokenType::ITOF, ident, lineNumber);
    if (lowerIdent == "ftoi") return SemanticToken(SemanticTokenType::FTOI, ident, lineNumber);

    return SemanticToken(SemanticTokenType::ID, ident, lineNumber);
}

SemanticToken SemanticLexer::parseSingleCharToken(char c) {
    position++;
    switch (c) {
    case '=': return SemanticToken(SemanticTokenType::ASSIGN, "=", lineNumber);
    case '+': return SemanticToken(SemanticTokenType::PLUS, "+", lineNumber);
    case '-': return SemanticToken(SemanticTokenType::MINUS, "-", lineNumber);
    case ';': return SemanticToken(SemanticTokenType::SEMICOLON, ";", lineNumber);
    case ',': return SemanticToken(SemanticTokenType::COMMA, ",", lineNumber);
    case '(': return SemanticToken(SemanticTokenType::LPAREN, "(", lineNumber);
    case ')': return SemanticToken(SemanticTokenType::RPAREN, ")", lineNumber);
    case '{': return SemanticToken(SemanticTokenType::LBRACE, "{", lineNumber);
    case '}': return SemanticToken(SemanticTokenType::RBRACE, "}", lineNumber);
    default: return SemanticToken(SemanticTokenType::ERROR, std::string(1, c), lineNumber);
    }
}

SemanticToken SemanticLexer::getNextToken() {
    skipWhitespace();

    if (endOfFile || position >= currentLine.size()) {
        return SemanticToken(SemanticTokenType::END_OF_FILE, "", lineNumber);
    }
    char c = currentLine[position];
    if (std::isdigit(static_cast<unsigned char>(c))) {
        return parseNumber();
    }
    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        return parseIdentifierOrKeyword();
    }
    return parseSingleCharToken(c);
}