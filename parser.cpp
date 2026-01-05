#include "parser.h"
#include <iostream>

Parser::Parser(Scanner& sc) : scanner(sc) {
    currentToken = scanner.getNextToken();
}

Parser::~Parser() {
}

void Parser::advance() {
    currentToken = scanner.getNextToken();
    if (currentToken.type == TokenType::ERROR) {
        error("Неизвестный символ '" + currentToken.value + "'");
    }
}

void Parser::eat(TokenType expected) {
    if (currentToken.type == expected) {
        advance();
    }
    else {
        std::string errorMsg = "Ожидалось " + Token::typeToString(expected) +
            ", но найдено " + Token::typeToString(currentToken.type) +
            " '" + currentToken.value + "'";
        error(errorMsg);
    }
}

void Parser::error(const std::string& message) {
    std::stringstream ss;
    ss << "в строке " << currentToken.line << ": " << message;
    throw std::runtime_error(ss.str());
}

ASTNode* Parser::parse() {
    if (currentToken.type == TokenType::END_OF_FILE) {
        error("Файл пуст");
    }

    ASTNode* root = new ASTNode(ASTNodeType::PROGRAM, "", 0, 0);
    root->addChild(parseFunction());

    if (currentToken.type != TokenType::END_OF_FILE) {
        error("Ожидался конец файла, но найдено " + currentToken.value);
    }

    return root;
}

ASTNode* Parser::parseFunction() {
    ASTNode* node = new ASTNode(ASTNodeType::FUNCTION, "", currentToken.line);
    node->addChild(parseBegin());
    node->addChild(parseDescriptions());
    node->addChild(parseOperators());
    node->addChild(parseEnd());
    return node;
}

ASTNode* Parser::parseBegin() {
    ASTNode* node = new ASTNode(ASTNodeType::TYPE, "", currentToken.line);

    if (currentToken.type == TokenType::INT_KW || currentToken.type == TokenType::FLOAT_KW) {
        node->value = currentToken.value;
        advance();
    }
    else {
        error("Ожидалось 'int' или 'float'");
    }

    node->addChild(parseFunctionName());

    eat(TokenType::LPAREN);
    eat(TokenType::RPAREN);
    eat(TokenType::LBRACE);

    return node;
}

ASTNode* Parser::parseEnd() {
    if (currentToken.type != TokenType::RETURN_KW) {
        error("Ожидалось 'return' в конце функции");
    }
    eat(TokenType::RETURN_KW);

    ASTNode* node = new ASTNode(ASTNodeType::IDENTIFIER, "", currentToken.line);
    if (currentToken.type == TokenType::ID) {
        node->value = currentToken.value;
        advance();
    }
    else {
        error("Ожидался идентификатор после return");
    }

    eat(TokenType::SEMICOLON);
    eat(TokenType::RBRACE);

    return node;
}

ASTNode* Parser::parseFunctionName() {
    ASTNode* node = new ASTNode(ASTNodeType::FUNCTION_NAME, "", currentToken.line);
    if (currentToken.type == TokenType::ID) {
        node->value = currentToken.value;
        advance();
    }
    else {
        error("Ожидалось имя функции (идентификатор)");
    }
    return node;
}

ASTNode* Parser::parseDescriptions() {
    ASTNode* node = new ASTNode(ASTNodeType::DESCRIPTIONS, "", currentToken.line);

    while (currentToken.type == TokenType::INT_KW || currentToken.type == TokenType::FLOAT_KW) {
        node->addChild(parseDescr());
    }

    return node;
}

ASTNode* Parser::parseDescr() {
    ASTNode* node = new ASTNode(ASTNodeType::DESCRIPTION, "", currentToken.line);
    node->addChild(parseType());
    node->addChild(parseVarList());
    eat(TokenType::SEMICOLON);
    return node;
}

ASTNode* Parser::parseVarList() {
    ASTNode* node = new ASTNode(ASTNodeType::VAR_LIST, "", currentToken.line);

    if (currentToken.type == TokenType::ID) {
        ASTNode* idNode = new ASTNode(ASTNodeType::IDENTIFIER, currentToken.value, currentToken.line);
        node->addChild(idNode);
        advance();

        while (currentToken.type == TokenType::COMMA) {
            advance();
            if (currentToken.type == TokenType::ID) {
                idNode = new ASTNode(ASTNodeType::IDENTIFIER, currentToken.value, currentToken.line);
                node->addChild(idNode);
                advance();
            }
            else {
                error("Ожидался идентификатор после запятой");
            }
        }
    }
    else {
        error("Ожидался идентификатор в списке переменных");
    }

    return node;
}

ASTNode* Parser::parseType() {
    ASTNode* node = new ASTNode(ASTNodeType::TYPE, "", currentToken.line);

    if (currentToken.type == TokenType::INT_KW || currentToken.type == TokenType::FLOAT_KW) {
        node->value = currentToken.value;
        advance();
    }
    else {
        error("Ожидалось 'int' или 'float'");
    }

    return node;
}

ASTNode* Parser::parseOperators() {
    ASTNode* node = new ASTNode(ASTNodeType::OPERATORS, "", currentToken.line);

    while (currentToken.type == TokenType::ID ||
        currentToken.type == TokenType::SEMICOLON ||
        currentToken.type == TokenType::ASSIGN_OP) {

        if (currentToken.type == TokenType::SEMICOLON) {
            error("Пустой оператор");
        }

        if (currentToken.type == TokenType::ASSIGN_OP) {
            error("Ожидался идентификатор перед '='");
        }

        node->addChild(parseOp());
    }

    if (currentToken.type != TokenType::RETURN_KW) {
        if (currentToken.type != TokenType::ID &&
            currentToken.type != TokenType::END_OF_FILE) {
            error("Ожидался оператор присваивания или 'return'");
        }
    }

    return node;
}

ASTNode* Parser::parseOp() {
    if (currentToken.type == TokenType::ID) {
        ASTNode* assignmentNode = new ASTNode(ASTNodeType::ASSIGNMENT, "", currentToken.line);
        ASTNode* leftNode = new ASTNode(ASTNodeType::IDENTIFIER, currentToken.value, currentToken.line);
        assignmentNode->addChild(leftNode);
        advance();
        eat(TokenType::ASSIGN_OP);
        assignmentNode->addChild(parseExpr());
        eat(TokenType::SEMICOLON);

        return assignmentNode;
    }
    else {
        error("Ожидался идентификатор для оператора присваивания");
    }

    return nullptr;
}

ASTNode* Parser::parseSimpleExpr() {
    ASTNode* node = new ASTNode(ASTNodeType::SIMPLE_EXPR, "", currentToken.line);

    if (currentToken.type == TokenType::MINUS_OP) {
        error("Унарный минус не поддерживается. Используйте '0 - значение' вместо '-значение'");
    }

    if (currentToken.type == TokenType::ID) {
        ASTNode* idNode = new ASTNode(ASTNodeType::IDENTIFIER, currentToken.value, currentToken.line);
        node->addChild(idNode);
        advance();
    }
    else if (currentToken.type == TokenType::CONST || currentToken.type == TokenType::REAL_CONST) {
        ASTNode* constNode = new ASTNode(ASTNodeType::CONSTANT, currentToken.value, currentToken.line);
        node->addChild(constNode);
        advance();
    }
    else if (currentToken.type == TokenType::LPAREN) {
        advance();

        if (currentToken.type == TokenType::RPAREN) {
            error("Пустые скобки в выражении");
        }

        node->addChild(parseExpr());

        if (currentToken.type != TokenType::RPAREN) {
            error("Ожидалась закрывающая скобка ')'");
        }
        eat(TokenType::RPAREN);
    }
    else if (currentToken.type == TokenType::ITOF_KW) {
        ASTNode* itofNode = new ASTNode(ASTNodeType::ITOF_EXPR, "", currentToken.line);
        advance();

        if (currentToken.type != TokenType::LPAREN) {
            error("Ожидалась '(' после itof");
        }
        eat(TokenType::LPAREN);

        if (currentToken.type == TokenType::RPAREN) {
            error("Функция itof требует аргумент");
        }

        itofNode->addChild(parseExpr());

        if (currentToken.type != TokenType::RPAREN) {
            error("Ожидалась ')' после выражения в itof");
        }
        eat(TokenType::RPAREN);

        node->addChild(itofNode);
    }
    else if (currentToken.type == TokenType::FTOI_KW) {
        ASTNode* ftoiNode = new ASTNode(ASTNodeType::FTOI_EXPR, "", currentToken.line);
        advance();

        if (currentToken.type != TokenType::LPAREN) {
            error("Ожидалась '(' после ftoi");
        }
        eat(TokenType::LPAREN);

        if (currentToken.type == TokenType::RPAREN) {
            error("Функция ftoi требует аргумент");
        }

        ftoiNode->addChild(parseExpr());

        if (currentToken.type != TokenType::RPAREN) {
            error("Ожидалась ')' после выражения в ftoi");
        }
        eat(TokenType::RPAREN);

        node->addChild(ftoiNode);
    }
    else {
        error("Ожидался идентификатор, константа, скобки, itof или ftoi");
    }

    return node;
}

ASTNode* Parser::parseExpr() {
    if (currentToken.type == TokenType::END_OF_FILE) {
        error("Неожиданный конец файла в выражении");
    }

    ASTNode* node = parseSimpleExpr();

    while (currentToken.type == TokenType::PLUS_OP || currentToken.type == TokenType::MINUS_OP) {
        ASTNode* binOpNode = new ASTNode(ASTNodeType::BINARY_OP, "", currentToken.line);
        binOpNode->value = currentToken.value;

        binOpNode->addChild(node);
        advance();

        if (currentToken.type == TokenType::END_OF_FILE ||
            currentToken.type == TokenType::SEMICOLON ||
            currentToken.type == TokenType::RPAREN) {
            error("Ожидалось выражение после оператора");
        }

        binOpNode->addChild(parseSimpleExpr());
        node = binOpNode;
    }
    return node;
}