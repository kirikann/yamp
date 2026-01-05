#include "semantic_parser.h"
#include <sstream>

SemanticParser::SemanticParser(const std::string& filename) : lexer(filename),
inConversionFunction(false) {
    advance();
}

void SemanticParser::advance() {
    currentToken = lexer.getNextToken();
}

void SemanticParser::match(SemanticTokenType expected) {
    if (currentToken.type == expected) {
        advance();
    }
    else {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидался токен "
            << semanticTokenTypeToString(expected) << ", получен "
            << semanticTokenTypeToString(currentToken.type);
        error(ss.str());
    }
}

std::string SemanticParser::matchAndGetValue(SemanticTokenType expected) {
    std::string value = currentToken.value;

    if (currentToken.type == expected) {
        advance();
        return value;
    }
    else {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидался токен "
            << semanticTokenTypeToString(expected) << ", получен "
            << semanticTokenTypeToString(currentToken.type);
        error(ss.str());
        return "";
    }
}

void SemanticParser::error(const std::string& message) {
    errorTable.addError(message);
}

std::string SemanticParser::typeToString(DataType type) {
    switch (type) {
    case DataType::INT: return "целое";
    case DataType::FLOAT: return "вещественное";
    case DataType::VOID: return "void";
    default: return "ошибка";
    }
}

bool SemanticParser::declareVariable(const std::string& name, DataType type, int line) {
    if (symbolTable.isDeclared(name)) {
        SemanticSymbol* symbol = symbolTable.lookup(name);
        std::stringstream ss;
        ss << "Строка " << line << ": Переменная '" << name
            << "' уже объявлена на строке " << symbol->declarationLine;
        error(ss.str());
        return false;
    }

    return symbolTable.declare(name, type, line);
}

DataType SemanticParser::getVariableType(const std::string& name) {
    SemanticSymbol* symbol = symbolTable.lookup(name);
    if (symbol == nullptr) {
        return DataType::ERROR;
    }
    return symbol->type;
}

void SemanticParser::checkImplicitConversion(const std::string& context,
    DataType fromType, DataType toType,
    int line, const std::string& varName) {

    if (fromType != toType && fromType != DataType::ERROR &&
        toType != DataType::ERROR && !inConversionFunction) {

        std::stringstream ss;
        ss << "Строка " << line << ": ";

        if (!varName.empty()) {
            ss << "Неявное преобразование при присваивании переменной '"
                << varName << "': ";
        }
        else {
            ss << "Неявное преобразование " << context << ": ";
        }

        ss << "из '" << typeToString(fromType) << "' в '"
            << typeToString(toType) << "' запрещено. Используйте ";

        if (toType == DataType::INT && fromType == DataType::FLOAT) {
            ss << "ftoi()";
        }
        else if (toType == DataType::FLOAT && fromType == DataType::INT) {
            ss << "itof()";
        }

        ss << ".";
        error(ss.str());
    }
}

void SemanticParser::parseFunction() {
    parseBegin();
    parseDescriptions();
    parseOperators();
    parseEnd();
}

void SemanticParser::parseBegin() {
    DataType type;
    parseType(type);
    functionReturnType = type;

    if (currentToken.type == SemanticTokenType::ID) {
        functionName = currentToken.value;
        match(SemanticTokenType::ID);
    }
    else {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидалось имя функции";
        error(ss.str());
        return;
    }

    match(SemanticTokenType::LPAREN);
    match(SemanticTokenType::RPAREN);
    match(SemanticTokenType::LBRACE);

    outputCode += typeToString(functionReturnType) + " " +
        functionName + " ( ) { ";
}

void SemanticParser::parseEnd() {
    if (currentToken.type != SemanticTokenType::RETURN) {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидался оператор return";
        error(ss.str());
        return;
    }
    match(SemanticTokenType::RETURN);

    if (currentToken.type == SemanticTokenType::ID) {
        std::string returnVar = currentToken.value;
        DataType varType = getVariableType(returnVar);

        if (varType == DataType::ERROR) {
            std::stringstream ss;
            ss << "Строка " << currentToken.line << ": Необъявленная переменная '"
                << returnVar << "' в операторе return";
            error(ss.str());
        }
        else if (varType != functionReturnType) {
            std::stringstream ss;
            ss << "Строка " << currentToken.line << ": Тип возвращаемого значения '"
                << typeToString(varType) << "' не соответствует типу функции '"
                << typeToString(functionReturnType) << "'";
            error(ss.str());
        }

        outputCode += returnVar + " return";
        match(SemanticTokenType::ID);
    }
    else {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидался идентификатор после return";
        error(ss.str());
        return;
    }

    match(SemanticTokenType::SEMICOLON);
    match(SemanticTokenType::RBRACE);

    outputCode += " ; } ";
}

void SemanticParser::parseDescriptions() {
    while (currentToken.type == SemanticTokenType::INT ||
        currentToken.type == SemanticTokenType::FLOAT) {
        parseDescr();
    }
}

void SemanticParser::parseOperators() {
    while (currentToken.type == SemanticTokenType::ID ||
        currentToken.type == SemanticTokenType::RETURN) {
        if (currentToken.type == SemanticTokenType::RETURN) {
            break;
        }
        parseOp();
    }
}

void SemanticParser::parseDescr() {
    DataType varType;
    parseType(varType);

    bool first = true;

    while (true) {
        if (currentToken.type == SemanticTokenType::ID) {
            std::string varName = currentToken.value;
            int line = currentToken.line;

            bool declared = declareVariable(varName, varType, line);

            match(SemanticTokenType::ID);

            DataType initType = DataType::ERROR;
            std::string initExpr = "";

            if (currentToken.type == SemanticTokenType::ASSIGN) {
                match(SemanticTokenType::ASSIGN);
                initExpr = parseExpr(initType, true);

                if (initType != DataType::ERROR && varType != initType) {
                    checkImplicitConversion("при инициализации", initType, varType,
                        currentToken.line, varName);
                }
            }

            if (!first) outputCode += " , ";
            outputCode += typeToString(varType) + " " + varName;

            if (!initExpr.empty()) {
                outputCode += " = " + initExpr + " " + varName + " =";
            }

            first = false;

            if (currentToken.type == SemanticTokenType::COMMA) {
                match(SemanticTokenType::COMMA);
                continue;
            }
            else {
                break;
            }
        }
        else {
            std::stringstream ss;
            ss << "Строка " << currentToken.line << ": Ожидался идентификатор";
            error(ss.str());
            break;
        }
    }

    match(SemanticTokenType::SEMICOLON);
    outputCode += "; ";
}

void SemanticParser::parseType(DataType& type) {
    if (currentToken.type == SemanticTokenType::INT) {
        type = DataType::INT;
        match(SemanticTokenType::INT);
    }
    else if (currentToken.type == SemanticTokenType::FLOAT) {
        type = DataType::FLOAT;
        match(SemanticTokenType::FLOAT);
    }
    else {
        type = DataType::ERROR;
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидался тип данных (int или float)";
        error(ss.str());
    }
}

void SemanticParser::parseOp() {
    if (currentToken.type != SemanticTokenType::ID) {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидался идентификатор";
        error(ss.str());
        return;
    }

    std::string varName = currentToken.value;
    DataType varType = getVariableType(varName);

    if (varType == DataType::ERROR) {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Необъявленная переменная '"
            << varName << "'";
        error(ss.str());
    }

    std::string targetVar = currentToken.value;
    match(SemanticTokenType::ID);

    match(SemanticTokenType::ASSIGN);

    DataType exprType;
    std::string exprPostfix = parseExpr(exprType, true);

    outputCode += exprPostfix + " " + targetVar + " = ";

    if (varType != DataType::ERROR && exprType != DataType::ERROR && varType != exprType) {
        checkImplicitConversion("при присваивании", exprType, varType,
            currentToken.line, varName);
    }

    match(SemanticTokenType::SEMICOLON);
    outputCode += "; ";
}

std::string SemanticParser::parseExpr(DataType& exprType, bool inAssignment) {
    DataType leftType;
    std::string leftPostfix = parseSimpleExpr(leftType);

    if (currentToken.type == SemanticTokenType::PLUS ||
        currentToken.type == SemanticTokenType::MINUS) {

        std::string op = currentToken.value;
        match(currentToken.type);

        DataType rightType;
        std::string rightPostfix = parseExpr(rightType, inAssignment);

        if (leftType != rightType && leftType != DataType::ERROR &&
            rightType != DataType::ERROR && !inConversionFunction) {

            std::stringstream ss;
            ss << "Строка " << currentToken.line
                << ": Неявное преобразование в операции '" << op
                << "': '" << typeToString(leftType)
                << "' и '" << typeToString(rightType)
                << "'. Используйте itof() или ftoi().";
            error(ss.str());
            exprType = DataType::ERROR;
        }
        else {
            exprType = (leftType != DataType::ERROR) ? leftType : rightType;
        }

        return leftPostfix + " " + rightPostfix + " " + op;
    }

    exprType = leftType;
    return leftPostfix;
}

std::string SemanticParser::parseSimpleExpr(DataType& exprType) {
    switch (currentToken.type) {
    case SemanticTokenType::ID: {
        std::string idName = currentToken.value;
        DataType varType = getVariableType(idName);

        if (varType == DataType::ERROR) {
            std::stringstream ss;
            ss << "Строка " << currentToken.line << ": Необъявленная переменная '"
                << idName << "'";
            error(ss.str());
            exprType = DataType::ERROR;
        }
        else {
            exprType = varType;
        }

        match(SemanticTokenType::ID);
        return idName;
    }

    case SemanticTokenType::INT_NUM:
        exprType = DataType::INT;
        return matchAndGetValue(SemanticTokenType::INT_NUM);

    case SemanticTokenType::FLOAT_NUM:
        exprType = DataType::FLOAT;
        return matchAndGetValue(SemanticTokenType::FLOAT_NUM);

    case SemanticTokenType::LPAREN: {
        match(SemanticTokenType::LPAREN);
        std::string result = parseExpr(exprType);
        match(SemanticTokenType::RPAREN);
        return result;
    }

    case SemanticTokenType::ITOF: {
        bool oldInConversion = inConversionFunction;
        inConversionFunction = true;

        match(SemanticTokenType::ITOF);
        match(SemanticTokenType::LPAREN);
        DataType argType;
        std::string argPostfix = parseExpr(argType);
        match(SemanticTokenType::RPAREN);

        if (argType != DataType::INT && argType != DataType::ERROR) {
            std::stringstream ss;
            ss << "Строка " << currentToken.line
                << ": Функция itof ожидает целый аргумент, получен "
                << typeToString(argType);
            error(ss.str());
        }

        exprType = DataType::FLOAT;
        inConversionFunction = oldInConversion;

        return argPostfix + " itof";
    }

    case SemanticTokenType::FTOI: {
        bool oldInConversion = inConversionFunction;
        inConversionFunction = true;

        match(SemanticTokenType::FTOI);
        match(SemanticTokenType::LPAREN);
        DataType argType;
        std::string argPostfix = parseExpr(argType);
        match(SemanticTokenType::RPAREN);

        if (argType != DataType::FLOAT && argType != DataType::ERROR) {
            std::stringstream ss;
            ss << "Строка " << currentToken.line
                << ": Функция ftoi ожидает вещественный аргумент, получен "
                << typeToString(argType);
            error(ss.str());
        }

        exprType = DataType::INT;
        inConversionFunction = oldInConversion;

        return argPostfix + " ftoi";
    }

    default: {
        std::stringstream ss;
        ss << "Строка " << currentToken.line << ": Ожидалось простое выражение";
        error(ss.str());
        exprType = DataType::ERROR;
        return "";
    }
    }
}

bool SemanticParser::parse() {
    try {
        parseFunction();
        if (errorTable.getErrorCount() > 0) {
            outputCode.clear();
            return false;
        }
        return true;
    }
    catch (...) {
        error("Неожиданная ошибка при разборе");
        outputCode.clear();
        return false;
    }
}

const std::string& SemanticParser::getError(int index) const {
    return errorTable.getError(index);
}