#include "ast.h"
#include <sstream>

ASTNode::ASTNode(ASTNodeType t, const std::string& v, int l, int c)
    : type(t), value(v), line(l), column(c), childCount(0) {
    for (int i = 0; i < MAX_CHILDREN; i++) {
        children[i] = nullptr;
    }
}

ASTNode::~ASTNode() {
    for (int i = 0; i < childCount; i++) {
        if (children[i]) {
            delete children[i];
        }
    }
}

void ASTNode::addChild(ASTNode* child) {
    if (childCount < MAX_CHILDREN) {
        children[childCount++] = child;
    }
}

ASTNode* ASTNode::getChild(int index) const {
    if (index >= 0 && index < childCount) {
        return children[index];
    }
    return nullptr;
}

int ASTNode::getChildCount() const {
    return childCount;
}

std::string ASTNode::toString(int indent) const {
    std::ostringstream oss;
    std::string indentStr(indent, ' ');

    oss << indentStr << typeToString(type);
    if (!value.empty()) {
        oss << " [" << value << "]";
    }
    oss << " (строка: " << line << ")\n";

    for (int i = 0; i < childCount; i++) {
        if (children[i]) {
            oss << children[i]->toString(indent + 2);
        }
    }

    return oss.str();
}

std::string ASTNode::typeToString(ASTNodeType type) {
    switch (type) {
    case ASTNodeType::PROGRAM: return "PROGRAM";
    case ASTNodeType::FUNCTION: return "FUNCTION";
    case ASTNodeType::FUNCTION_NAME: return "FUNCTION_NAME";
    case ASTNodeType::DESCRIPTIONS: return "DESCRIPTIONS";
    case ASTNodeType::DESCRIPTION: return "DESCRIPTION";
    case ASTNodeType::VAR_LIST: return "VAR_LIST";
    case ASTNodeType::TYPE: return "TYPE";
    case ASTNodeType::OPERATORS: return "OPERATORS";
    case ASTNodeType::OPERATOR: return "OPERATOR";
    case ASTNodeType::ASSIGNMENT: return "ASSIGNMENT";
    case ASTNodeType::EXPRESSION: return "EXPRESSION";
    case ASTNodeType::SIMPLE_EXPR: return "SIMPLE_EXPR";
    case ASTNodeType::IDENTIFIER: return "IDENTIFIER";
    case ASTNodeType::CONSTANT: return "CONSTANT";
    case ASTNodeType::ITOF_EXPR: return "ITOF_EXPR";
    case ASTNodeType::FTOI_EXPR: return "FTOI_EXPR";
    case ASTNodeType::BINARY_OP: return "BINARY_OP";
    default: return "UNKNOWN";
    }
}