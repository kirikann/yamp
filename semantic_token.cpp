#include "semantic_token.h"
#include <string>
#include <ostream>

std::string semanticTokenTypeToString(SemanticTokenType type) {
    switch (type) {
    case SemanticTokenType::INT: return "INT";
    case SemanticTokenType::FLOAT: return "FLOAT";
    case SemanticTokenType::RETURN: return "RETURN";
    case SemanticTokenType::PROGRAM: return "PROGRAM";
    case SemanticTokenType::END: return "END";
    case SemanticTokenType::ITOF: return "ITOF";
    case SemanticTokenType::FTOI: return "FTOI";
    case SemanticTokenType::ID: return "ID";
    case SemanticTokenType::INT_NUM: return "INT_NUM";
    case SemanticTokenType::FLOAT_NUM: return "FLOAT_NUM";
    case SemanticTokenType::ASSIGN: return "ASSIGN";
    case SemanticTokenType::PLUS: return "PLUS";
    case SemanticTokenType::MINUS: return "MINUS";
    case SemanticTokenType::SEMICOLON: return "SEMICOLON";
    case SemanticTokenType::COMMA: return "COMMA";
    case SemanticTokenType::LPAREN: return "LPAREN";
    case SemanticTokenType::RPAREN: return "RPAREN";
    case SemanticTokenType::LBRACE: return "LBRACE";
    case SemanticTokenType::RBRACE: return "RBRACE";
    case SemanticTokenType::END_OF_FILE: return "END_OF_FILE";
    case SemanticTokenType::ERROR: return "ERROR";
    default: return "UNKNOWN";
    }
}

std::ostream& operator<<(std::ostream& os, const SemanticToken& token) {
    os << "Token(" << semanticTokenTypeToString(token.type)
        << ", \"" << token.value << "\", строка: " << token.line << ")";
    return os;
}