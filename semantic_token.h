#ifndef SEMANTIC_TOKEN_H
#define SEMANTIC_TOKEN_H
#include <string>

enum class SemanticTokenType {
    INT, FLOAT, RETURN, PROGRAM, END,
    ITOF, FTOI,
    ID, INT_NUM, FLOAT_NUM,
    ASSIGN, PLUS, MINUS, SEMICOLON, COMMA,
    LPAREN, RPAREN, LBRACE, RBRACE,
    END_OF_FILE, ERROR
};

struct SemanticToken {
    SemanticTokenType type;
    std::string value;
    int line;

    SemanticToken(SemanticTokenType t = SemanticTokenType::END_OF_FILE,
        const std::string& v = "", int l = 0)
        : type(t), value(v), line(l) {
    }
};

std::ostream& operator<<(std::ostream& os, const SemanticToken& token);
std::string semanticTokenTypeToString(SemanticTokenType type);

#endif 