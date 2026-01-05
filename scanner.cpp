#include "scanner.h"

Scanner::Scanner(std::ifstream& in)
    : input(in), line(1), currentChar(' '), isEof(false) {
    if (!input.eof()) {
        input.get(currentChar);
    }
    else {
        isEof = true;
        currentChar = '\0';
    }
}

void Scanner::advance() {
    if (!isEof && input.get(currentChar)) {
        if (currentChar == '\n') line++;
    }
    else {
        isEof = true;
        currentChar = '\0';
    }
}

char Scanner::peek() {
    if (isEof) return '\0';
    char next = input.peek();
    return next == EOF ? '\0' : next;
}

void Scanner::skipWhitespace() {
    while (!isEof && (currentChar == ' ' || currentChar == '\t' ||
        currentChar == '\n' || currentChar == '\r')) {
        advance();
    }
}

bool Scanner::isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool Scanner::isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool Scanner::isAlphaNumeric(char c) {
    return isAlpha(c) || isDigit(c);
}

Token Scanner::getNextToken() {
    skipWhitespace();

    if (isEof || currentChar == '\0') {
        return Token(TokenType::END_OF_FILE, "", line);
    }

    int startLine = line;

    if (isAlpha(currentChar)) {
        char buffer[256];
        int pos = 0;

        while (isAlphaNumeric(currentChar) && pos < 255) {
            buffer[pos++] = currentChar;
            advance();
        }
        buffer[pos] = '\0';

        std::string identifier(buffer);

        if (identifier == "Function") return Token(TokenType::FUNCTION_KW, identifier, startLine);
        if (identifier == "int") return Token(TokenType::INT_KW, identifier, startLine);
        if (identifier == "float") return Token(TokenType::FLOAT_KW, identifier, startLine);
        if (identifier == "itof") return Token(TokenType::ITOF_KW, identifier, startLine);
        if (identifier == "ftoi") return Token(TokenType::FTOI_KW, identifier, startLine);
        if (identifier == "return") return Token(TokenType::RETURN_KW, identifier, startLine);

        return Token(TokenType::ID, identifier, startLine);
    }

    if (isDigit(currentChar)) {
        char buffer[256];
        int pos = 0;
        bool isFloat = false;

        while (isDigit(currentChar) && pos < 255) {
            buffer[pos++] = currentChar;
            advance();
        }

        if (currentChar == '.') {
            isFloat = true;
            buffer[pos++] = currentChar;
            advance();

            while (isDigit(currentChar) && pos < 255) {
                buffer[pos++] = currentChar;
                advance();
            }
        }
        buffer[pos] = '\0';

        std::string number(buffer);
        return Token(isFloat ? TokenType::REAL_CONST : TokenType::CONST, number, startLine);
    }

    char current = currentChar;
    advance();

    switch (current) {
    case '+': return Token(TokenType::PLUS_OP, "+", startLine);
    case '-': return Token(TokenType::MINUS_OP, "-", startLine);
    case '=': return Token(TokenType::ASSIGN_OP, "=", startLine);
    case ',': return Token(TokenType::COMMA, ",", startLine);
    case ';': return Token(TokenType::SEMICOLON, ";", startLine);
    case '(': return Token(TokenType::LPAREN, "(", startLine);
    case ')': return Token(TokenType::RPAREN, ")", startLine);
    case '{': return Token(TokenType::LBRACE, "{", startLine);
    case '}': return Token(TokenType::RBRACE, "}", startLine);
    case '.': return Token(TokenType::DOT, ".", startLine);
    }

    char errorChar[2] = { current, '\0' };
    return Token(TokenType::ERROR, errorChar, startLine);
}