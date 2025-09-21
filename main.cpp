#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "ScopeTable.h" // Include your ScopeTable header
#include "SymbolInfo.h" // Include your SymbolInfo header

int main() {
    // Define a suitable hash table size. For this problem, a fixed size is acceptable.
    // In a real compiler, this might be dynamic or configured.
    const int HASH_TABLE_SIZE = 7; // A prime number often helps with hash distribution
    ScopeTable scopeTable(HASH_TABLE_SIZE);

    std::ifstream inputFile("input.txt");   // Input file containing commands
    std::ofstream outputFile("output.txt"); // Output file for results and errors

    std::string line;
    int lineNumber = 0; // To track line numbers for error reporting

    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input.txt" << std::endl;
        return 1;
    }
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not open output.txt" << std::endl;
        return 1;
    }

    while (getline(inputFile, line)) {
        lineNumber++;
        outputFile << "Line " << lineNumber << ": " << line << std::endl; // Echo input command

        std::stringstream ss(line);
        char command;
        ss >> command;

        if (command == 'I') {
            std::string name, type;
            if (ss >> name >> type) { // Attempt to read name and type
                if (!scopeTable.insert(name, type)) {
                    outputFile << "   Error: " << name << " is already declared" << std::endl;
                } else {
                    outputFile << "   Successfully inserted <" << name << ", " << type << ">" << std::endl;
                }
            } else {
                outputFile << "   Error: Invalid INSERT command format. Usage: I <name> <type>" << std::endl;
            }
        } else if (command == 'L') {
            std::string name;
            if (ss >> name) { // Attempt to read name
                SymbolInfo* symbol = scopeTable.lookup(name);
                if (symbol) {
                    outputFile << "   Found <" << symbol->name << ", " << symbol->type << ">" << std::endl;
                } else {
                    outputFile << "   Error: " << name << " is not an identified symbol" << std::endl;
                }
            } else {
                outputFile << "   Error: Invalid LOOKUP command format. Usage: L <name>" << std::endl;
            }
        } else if (command == 'P') {
            outputFile << "   --- Current Scope Table ---" << std::endl;
            scopeTable.print(outputFile);
            outputFile << "   ---------------------------" << std::endl;
        } else if (command == 'Q') {
            outputFile << "   Quitting program." << std::endl;
            break; // Exit the loop and program
        } else {
            // Handle empty lines or invalid commands
            if (!line.empty()) {
                outputFile << "   Error: Unknown command '" << command << "'" << std::endl;
            } else {
                outputFile << "   Warning: Empty line skipped." << std::endl;
            }
        }
        outputFile << std::endl; // Add a blank line for readability in output
    }

    inputFile.close();
    outputFile.close();

    return 0;
}