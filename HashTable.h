#ifndef HASHTABLE_H
#define HASHTABLE_H
#include "Token.h" 

struct HashNode {
    Token token;
    HashNode* next;
};

class HashTable {
private:
    HashNode** table; 
    int size;        
    int count;        
    int hashFunction(const std::string& key) const;

public:
    HashTable(int tableSize = 100);
    ~HashTable();
    Token& addToken(const Token& token);
    HashNode* getChain(int index) const;
    int getSize() const;
};

#endif