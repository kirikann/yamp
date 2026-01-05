#include "semantic_hash_table.h"
#include <sstream>

SemanticHashTable::SemanticHashTable() : errorCount(0) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

SemanticHashTable::~SemanticHashTable() {
    clear();
}

bool SemanticHashTable::declare(const std::string& name, DataType type, int line) {
    int index = hash(name);

    SemanticSymbol* current = table[index];
    while (current != nullptr) {
        if (current->name == name && current->declared) {
            std::stringstream ss;
            ss << "Строка " << line << ": Переменная '" << name
                << "' уже объявлена на строке " << current->declarationLine;
            addError(ss.str());
            return false;
        }
        current = current->next;
    }

    SemanticSymbol* newSymbol = new SemanticSymbol(name, type, true, line, table[index]);
    table[index] = newSymbol;

    return true;
}

SemanticSymbol* SemanticHashTable::lookup(const std::string& name) {
    int index = hash(name);
    SemanticSymbol* current = table[index];

    while (current != nullptr) {
        if (current->name == name && current->declared) {
            return current;
        }
        current = current->next;
    }

    return nullptr;
}

bool SemanticHashTable::isDeclared(const std::string& name) {
    return lookup(name) != nullptr;
}

void SemanticHashTable::addError(const std::string& error) {
    if (errorCount < MAX_ERRORS) {
        errors[errorCount++] = error;
    }
}

const std::string& SemanticHashTable::getError(int index) const {
    static std::string empty = "";
    if (index >= 0 && index < errorCount) {
        return errors[index];
    }
    return empty;
}

void SemanticHashTable::clear() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        SemanticSymbol* current = table[i];
        while (current != nullptr) {
            SemanticSymbol* toDelete = current;
            current = current->next;
            delete toDelete;
        }
        table[i] = nullptr;
    }
    errorCount = 0;
}