#ifndef AST_H
#define AST_H
#include <string>

enum class ASTNodeType {
    PROGRAM,
    FUNCTION,
    FUNCTION_NAME,
    DESCRIPTIONS,
    DESCRIPTION,
    VAR_LIST,
    TYPE,
    OPERATORS,
    OPERATOR,
    ASSIGNMENT,
    EXPRESSION,
    SIMPLE_EXPR,
    IDENTIFIER,
    CONSTANT,
    ITOF_EXPR,
    FTOI_EXPR,
    BINARY_OP
};

class ASTNode {
private:
    static const int MAX_CHILDREN = 100;
    ASTNode* children[MAX_CHILDREN];
    int childCount;

public:
    ASTNodeType type;
    std::string value;
    int line;
    int column;

    ASTNode(ASTNodeType t, const std::string& v = "", int l = 0, int c = 0);
    ~ASTNode();

    void addChild(ASTNode* child);
    ASTNode* getChild(int index) const;
    int getChildCount() const;

    std::string toString(int indent = 0) const;
    static std::string typeToString(ASTNodeType type);
};

#endif