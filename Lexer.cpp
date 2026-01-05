#include "Lexer.h"
#include <algorithm>
#include <string>

Lexer::Lexer(std::ifstream& input, HashTable& table)
    : inputFile(input), currentChar('\0'), currentPosition(0), currentLineNumber(1), tokenTable(table) {
    if (std::getline(inputFile, currentLine)) {
        currentChar = currentLine.empty() ? '\0' : currentLine[0];
        currentPosition = 0;
    }
    else {
        currentChar = '\0';
    }
}

Lexer::~Lexer() {}

void Lexer::advance() {
    currentPosition++;
    if (currentPosition < currentLine.length()) {
        currentChar = currentLine[currentPosition];
    }
    else {
        if (std::getline(inputFile, currentLine)) {
            currentChar = currentLine.empty() ? '\0' : currentLine[0];
            currentPosition = 0;
            currentLineNumber++;
        }
        else {
            currentChar = '\0';
        }
    }
}

void Lexer::skipWhitespaceAndComments() {
    while (currentChar != '\0' && std::isspace(static_cast<unsigned char>(currentChar))) {
        advance();
    }
}

bool Lexer::isLetter(char c) {
    return std::isalpha(static_cast<unsigned char>(c));
}

bool Lexer::isDigit(char c) {
    return std::isdigit(static_cast<unsigned char>(c));
}

bool Lexer::isAlphaNumeric(char c) {
    return std::isalnum(static_cast<unsigned char>(c));
}

Token Lexer::recognizeIdentifier() {
    std::string lexeme = "";
    int startLine = currentLineNumber;
    bool hasDigit = false;

    const int keywordCount = 6;
    struct Keyword {
        const char* word;
        TokenType type;
    };

    Keyword keywords[keywordCount] = {
        {"Function", TokenType::FUNCTION_KW},
        {"return", TokenType::RETURN_KW},
        {"int", TokenType::INT_KW},
        {"float", TokenType::FLOAT_KW},
        {"itof", TokenType::ITOF_KW},
        {"ftoi", TokenType::FTOI_KW}
    };

    if (!isLetter(currentChar)) {
        std::string errorMsg = "Идентификатор должен начинаться с буквы: ";
        errorMsg += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::ERROR, errorMsg, startLine));
    }

    while (isLetter(currentChar) || isDigit(currentChar)) {
        if (isDigit(currentChar)) {
            hasDigit = true;
        }
        lexeme += currentChar;
        advance();
    }

    if (hasDigit) {
        return tokenTable.addToken(Token(TokenType::ERROR, "Идентификатор не может содержать цифры: " + lexeme, startLine));
    }

    std::string lowerLexeme = lexeme;
    std::transform(lowerLexeme.begin(), lowerLexeme.end(), lowerLexeme.begin(), ::tolower);

    size_t longestKeywordMatchLength = 0;
    TokenType matchedKeywordType = TokenType::ID;

    for (int i = 0; i < keywordCount; i++) {
        std::string kw = keywords[i].word;
        std::string lowerKw = kw;
        std::transform(lowerKw.begin(), lowerKw.end(), lowerKw.begin(), ::tolower);

        if (lowerLexeme.rfind(lowerKw, 0) == 0) {
            if (lowerKw.length() > longestKeywordMatchLength) {
                longestKeywordMatchLength = lowerKw.length();
                matchedKeywordType = keywords[i].type;
            }
        }
    }

    if (longestKeywordMatchLength > 0) {
        int numCharsToRewind = static_cast<int>(lexeme.length() - longestKeywordMatchLength);

        if (numCharsToRewind > 0) {
            currentPosition -= numCharsToRewind;
            currentChar = currentLine[currentPosition];
        }

        return tokenTable.addToken(Token(matchedKeywordType, lexeme.substr(0, longestKeywordMatchLength), startLine));
    }

    return tokenTable.addToken(Token(TokenType::ID, lexeme, startLine));
}

Token Lexer::recognizeNumber() {
    std::string lexeme = "";
    bool isReal = false;
    char startChar = currentChar;
    int startLine = currentLineNumber;

    if (startChar == '0') {
        lexeme += currentChar;
        advance();
        if (isDigit(currentChar)) {
            while (isDigit(currentChar)) {
                lexeme += currentChar;
                advance();
            }
            if (currentChar == '.') {
                lexeme += currentChar;
                advance();
                while (isDigit(currentChar)) {
                    lexeme += currentChar;
                    advance();
                }
            }
            return tokenTable.addToken(Token(TokenType::ERROR, "Число не может начинаться с 0, если это не сам 0: " + lexeme, startLine));
        }
    }
    else {
        while (isDigit(currentChar)) {
            lexeme += currentChar;
            advance();
        }
    }

    if (currentChar == '.') {
        isReal = true;
        lexeme += currentChar;
        advance();

        if (!isDigit(currentChar)) {
            return tokenTable.addToken(Token(TokenType::ERROR, "Неверный формат вещественного числа: ожидалась цифра после '.' в " + lexeme, startLine));
        }

        while (isDigit(currentChar)) {
            lexeme += currentChar;
            advance();
        }
    }

    if (isReal) {
        return tokenTable.addToken(Token(TokenType::REAL_CONST, lexeme, startLine));
    }
    else {
        return tokenTable.addToken(Token(TokenType::CONST, lexeme, startLine));
    }
}

Token Lexer::recognizeOperator() {
    std::string lexeme = "";
    int startLine = currentLineNumber;

    if (currentChar == '=') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::ASSIGN_OP, lexeme, startLine));
    }
    else if (currentChar == '+') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::PLUS_OP, lexeme, startLine));
    }
    else if (currentChar == '-') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::MINUS_OP, lexeme, startLine));
    }
    else if (currentChar == ',') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::COMMA, lexeme, startLine));
    }
    else if (currentChar == ';') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::SEMICOLON, lexeme, startLine));
    }
    else if (currentChar == '(') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::LPAREN, lexeme, startLine));
    }
    else if (currentChar == ')') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::RPAREN, lexeme, startLine));
    }
    else if (currentChar == '{') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::LBRACE, lexeme, startLine));
    }
    else if (currentChar == '}') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::RBRACE, lexeme, startLine));
    }
    else if (currentChar == '.') {
        lexeme += currentChar;
        advance();
        return tokenTable.addToken(Token(TokenType::DOT, lexeme, startLine));
    }

    std::string errorMsg = "Неизвестный символ: ";
    errorMsg += currentChar;
    advance();
    return tokenTable.addToken(Token(TokenType::ERROR, errorMsg, startLine));
}

Token Lexer::getNextToken() {
    skipWhitespaceAndComments();

    if (currentChar == '\0') {
        return Token(TokenType::END_OF_FILE, "", currentLineNumber);
    }

    if (isLetter(currentChar)) {
        return recognizeIdentifier();
    }
    else if (isDigit(currentChar)) {
        return recognizeNumber();
    }
    else {
        return recognizeOperator();
    }
}