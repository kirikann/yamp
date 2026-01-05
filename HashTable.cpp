#include "HashTable.h"
#include <iostream>
#include <algorithm>

HashTable::HashTable(int tableSize) : size(tableSize), count(0) {
    table = new HashNode * [size]; 
    for (int i = 0; i < size; ++i) {
        table[i] = nullptr;
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < size; ++i) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* next = current->next;
            delete current;
            current = next;
        }
    }
    delete[] table;
}

int HashTable::hashFunction(const std::string& key) const {
    unsigned long hash = 0;
    for (char c : key) {
        hash = (hash * 31) + c;
    }
    return hash % size; 
}

Token& HashTable::addToken(const Token& token) { 
    std::string lowerLexeme = token.value;
    std::transform(lowerLexeme.begin(), lowerLexeme.end(), lowerLexeme.begin(), ::tolower);

    int index = hashFunction(lowerLexeme);

    HashNode* current = table[index];
    while (current != nullptr) {
        if (current->token.value == token.value) {
            return current->token;
        }
        current = current->next;
    }

    HashNode* newNode = new HashNode{ token, table[index] };
    newNode->token.hashTableIndex = index;
    table[index] = newNode;
    count++;
    return newNode->token;
}

HashNode* HashTable::getChain(int index) const {
    if (index >= 0 && index < size) {
        return table[index];
    }
    return nullptr;
}

int HashTable::getSize() const {
    return size;
}