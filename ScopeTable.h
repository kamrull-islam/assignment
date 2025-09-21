#ifndef SCOPETABLE_H
#define SCOPETABLE_H

#include "SymbolInfo.h"
#include <vector>
#include <list>     // Using a list for chaining in hash table
#include <string>
#include <iostream> // For error messages or printing

class ScopeTable {
private:
    std::vector<std::list<SymbolInfo>> table;
    int size; // Number of buckets in the hash table

    // Private helper for hashing
    int getHashIndex(const std::string& name) {
        // Simple polynomial rolling hash function
        size_t hash = 0;
        for (char c : name) {
            hash = hash * 31 + c; // Multiplier 31 is a common choice
        }
        return hash % size; // Map hash to a bucket index
    }

public:
    // Constructor
    ScopeTable(int tableSize) : size(tableSize) {
        table.resize(size); // Initialize vector with 'size' empty lists
    }

    // Operations
    // Inserts a symbol. Returns true if successful, false if already declared.
    bool insert(const std::string& name, const std::string& type) {
        int index = getHashIndex(name);

        // Check for existing symbol with the same name
        for (const auto& symbol : table[index]) {
            if (symbol.name == name) {
                // Symbol with this name already exists
                return false;
            }
        }

        // If not found, insert new symbol
        table[index].emplace_back(name, type);
        return true;
    }

    // Looks up a symbol. Returns a pointer to SymbolInfo if found, nullptr otherwise.
    SymbolInfo* lookup(const std::string& name) {
        int index = getHashIndex(name);

        for (auto& symbol : table[index]) { // Use auto& for potential modification or to return pointer to actual element
            if (symbol.name == name) {
                return &symbol; // Found the symbol
            }
        }
        return nullptr; // Symbol not found
    }

    // Prints the scope table to the given output stream
    void print(std::ostream& os) {
        for (int i = 0; i < size; ++i) {
            if (!table[i].empty()) { // Only print buckets that are not empty
                os << "   Bucket " << i << ": ";
                for (const auto& symbol : table[i]) {
                    os << symbol << " "; // Uses overloaded operator<<
                }
                os << std::endl;
            }
        }
    }

    // Destructor (not strictly necessary with std::vector and std::list managing memory)
    ~ScopeTable() {}
};

#endif // SCOPETABLE_H