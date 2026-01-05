#ifndef SEMANTIC_HASH_TABLE_H
#define SEMANTIC_HASH_TABLE_H
#include <string>

enum class DataType {
    INT,
    FLOAT,
    VOID,
    ERROR
};

struct SemanticSymbol {
    std::string name;
    DataType type;
    bool declared;
    int declarationLine;
    SemanticSymbol* next;

    SemanticSymbol(const std::string& n = "", DataType t = DataType::VOID,
        bool d = false, int line = 0, SemanticSymbol* nxt = nullptr)
        : name(n), type(t), declared(d), declarationLine(line), next(nxt) {
    }
};

class SemanticHashTable {
private:
    static const int TABLE_SIZE = 101;
    static const int MAX_ERRORS = 1000;
    SemanticSymbol* table[TABLE_SIZE];
    std::string errors[MAX_ERRORS];
    int errorCount;

    int hash(const std::string& key) const {
        int hashValue = 0;
        int prime = 31;

        for (char ch : key) {
            hashValue = (hashValue * prime + ch) % TABLE_SIZE;
        }
        return hashValue % TABLE_SIZE;
    }

public:
    SemanticHashTable();
    ~SemanticHashTable();
    bool declare(const std::string& name, DataType type, int line);
    SemanticSymbol* lookup(const std::string& name);
    bool isDeclared(const std::string& name);
    void addError(const std::string& error);
    int getErrorCount() const { return errorCount; }
    const std::string& getError(int index) const;
    void clearErrors() { errorCount = 0; }
    void clear();
};

#endif