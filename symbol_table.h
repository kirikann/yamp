#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H
#include <string>

enum class SymbolType {
    VARIABLE,
    FUNCTION
};

struct Symbol {
    std::string name;
    SymbolType type;
    std::string dataType;
    int line;
    bool isUsed;
};

class SymbolTable {
private:
    static const int MAX_SYMBOLS = 1000;
    Symbol symbols[MAX_SYMBOLS];
    int symbolCount;

public:
    SymbolTable();

    bool addSymbol(const std::string& name, SymbolType symType, const std::string& dataType, int line);
    Symbol* findSymbol(const std::string& name);
    void clear();
    int getSymbolCount() const;
};

#endif