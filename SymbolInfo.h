#ifndef SYMBOLINFO_H
#define SYMBOLINFO_H

#include <string>
#include <iostream> // For operator<< if desired

class SymbolInfo {
public:
    std::string name;
    std::string type;

    // Constructor
    SymbolInfo(const std::string& name = "", const std::string& type = "")
        : name(name), type(type) {}

    // Equality operator for potential future use or direct comparisons if needed
    bool operator==(const SymbolInfo& other) const {
        return name == other.name && type == other.type;
    }

    // Optional: Stream insertion operator for easy printing
    friend std::ostream& operator<<(std::ostream& os, const SymbolInfo& info) {
        os << "<" << info.name << ", " << info.type << ">";
        return os;
    }
};

#endif // SYMBOLINFO_H