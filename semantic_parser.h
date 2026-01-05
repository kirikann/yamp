#ifndef SEMANTIC_PARSER_H
#define SEMANTIC_PARSER_H

#include "semantic_token.h"
#include "semantic_lexer.h"
#include "semantic_hash_table.h"
#include <string>

class SemanticParser {
private:
    SemanticLexer lexer;
    SemanticToken currentToken;
    SemanticHashTable symbolTable;
    SemanticHashTable errorTable;
    std::string outputCode;
    DataType functionReturnType;
    std::string functionName;
    bool inConversionFunction;
    void advance();
    void match(SemanticTokenType expected);
    std::string matchAndGetValue(SemanticTokenType expected);
    void error(const std::string& message);
    bool declareVariable(const std::string& name, DataType type, int line);
    DataType getVariableType(const std::string& name);
    std::string typeToString(DataType type);
    void checkImplicitConversion(const std::string& context, DataType fromType, DataType toType, int line, const std::string& varName = "");
    void parseFunction();
    void parseBegin();
    void parseEnd();
    void parseDescriptions();
    void parseOperators();
    void parseDescr();
    void parseType(DataType& type);
    void parseOp();
    std::string parseExpr(DataType& exprType, bool inAssignment = false);
    std::string parseSimpleExpr(DataType& exprType);

public:
    SemanticParser(const std::string& filename);
    bool parse();
    int getErrorCount() const { return errorTable.getErrorCount(); }
    const std::string& getError(int index) const;
    const std::string& getOutputCode() const { return outputCode; }
};

#endif