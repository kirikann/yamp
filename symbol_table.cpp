#include "symbol_table.h"

SymbolTable::SymbolTable() : symbolCount(0) {
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        symbols[i].isUsed = false;
    }
}

bool SymbolTable::addSymbol(const std::string& name, SymbolType symType,
    const std::string& dataType, int line) {

    for (int i = 0; i < symbolCount; i++) {
        if (symbols[i].isUsed && symbols[i].name == name) {
            return false;
        }
    }

    if (symbolCount < MAX_SYMBOLS) {
        symbols[symbolCount].name = name;
        symbols[symbolCount].type = symType;
        symbols[symbolCount].dataType = dataType;
        symbols[symbolCount].line = line;
        symbols[symbolCount].isUsed = true;
        symbolCount++;
        return true;
    }

    return false;
}

Symbol* SymbolTable::findSymbol(const std::string& name) {
    for (int i = 0; i < symbolCount; i++) {
        if (symbols[i].isUsed && symbols[i].name == name) {
            return &symbols[i];
        }
    }
    return nullptr;
}

void SymbolTable::clear() {
    symbolCount = 0;
}

int SymbolTable::getSymbolCount() const {
    return symbolCount;
}