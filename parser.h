#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"
#include "ast.h"
#include "symbol_table.h"

class Parser {
private:
    Scanner& scanner;
    Token currentToken;
    SymbolTable symbolTable;
    void advance();
    void eat(TokenType expected);
    void error(const std::string& message);
    ASTNode* parseFunction();
    ASTNode* parseBegin();
    ASTNode* parseEnd();
    ASTNode* parseFunctionName();
    ASTNode* parseDescriptions();
    ASTNode* parseDescr();
    ASTNode* parseVarList();
    ASTNode* parseType();
    ASTNode* parseOperators();
    ASTNode* parseOp();
    ASTNode* parseSimpleExpr();
    ASTNode* parseExpr();

public:
    Parser(Scanner& sc);
    ~Parser();
    ASTNode* parse();
};

#endif