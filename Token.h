#ifndef TOKEN_H
#define TOKEN_H
#include <string>
#include <sstream>

enum class TokenType {
    FUNCTION_KW,    
    RETURN_KW,      
    INT_KW,         
    FLOAT_KW,       
    ITOF_KW,        
    FTOI_KW,        
    ID,             
    CONST,          
    REAL_CONST,     
    ASSIGN_OP,     
    PLUS_OP,        
    MINUS_OP,       
    COMMA,          
    SEMICOLON,      
    LPAREN,         
    RPAREN,         
    LBRACE,        
    RBRACE,        
    DOT,           
    ERROR,          
    END_OF_FILE,   
    FUNCTION = FUNCTION_KW,
    RETURN = RETURN_KW,
    INT = INT_KW,
    FLOAT = FLOAT_KW,
    ITOF = ITOF_KW,
    FTOI = FTOI_KW,
    ASSIGN = ASSIGN_OP,
    PLUS = PLUS_OP,
    MINUS = MINUS_OP,
    INT_NUM = CONST,
    FLOAT_NUM = REAL_CONST
};

struct Token {
    TokenType type;
    std::string value;      
    int line;               
    int hashTableIndex;     

    Token(TokenType t = TokenType::ERROR, const std::string& val = "", int ln = 0, int idx = -1)
        : type(t), value(val), line(ln), hashTableIndex(idx) {
    }

    std::string getTokenTypeAsString() const {
        switch (type) {
        case TokenType::FUNCTION_KW: return "FUNCTION_KW";
        case TokenType::RETURN_KW: return "RETURN_KW";
        case TokenType::INT_KW: return "INT_KW";
        case TokenType::FLOAT_KW: return "FLOAT_KW";
        case TokenType::ITOF_KW: return "ITOF_KW";
        case TokenType::FTOI_KW: return "FTOI_KW";
        case TokenType::ID: return "ID";
        case TokenType::CONST: return "CONST";
        case TokenType::REAL_CONST: return "REAL_CONST";
        case TokenType::ASSIGN_OP: return "ASSIGN_OP";
        case TokenType::PLUS_OP: return "PLUS_OP";
        case TokenType::MINUS_OP: return "MINUS_OP";
        case TokenType::COMMA: return "COMMA";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::DOT: return "DOT";
        case TokenType::ERROR: return "ERROR";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
        default: return "UNKNOWN_TOKEN";
        }
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << getTokenTypeAsString() << " [" << value << "] (строка: " << line << ")";
        return oss.str();
    }

    static std::string typeToString(TokenType type) {
        return Token(type, "").getTokenTypeAsString();
    }

    std::string getLexeme() const { return value; }
    int getLineNumber() const { return line; }
};

#endif