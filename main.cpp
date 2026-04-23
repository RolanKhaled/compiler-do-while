#include "compiler.h"
#include <fstream>
#include <iostream>

static string readFile(const string& path) {
    std::ifstream input(path);
    if (!input.is_open()) {
        throw std::runtime_error("Unable to open input file: " + path);
    }
    std::ostringstream content;
    content << input.rdbuf();
    return content.str();
}

static void writeFile(const string& path, const string& content) {
    std::ofstream output(path);
    if (!output.is_open()) {
        throw std::runtime_error("Unable to write to file: " + path);
    }
    output << content;
}

static void writeLines(const string& path, const vector<string>& lines) {
    std::ofstream output(path);
    if (!output.is_open()) {
        throw std::runtime_error("Unable to write to file: " + path);
    }
    for (const string& line : lines) {
        output << line << '\n';
    }
}

static string formatSymbolTable(const vector<SymbolInfo>& symbolTable) {
    ostringstream out;
    out << "Name | Type | Declared Line\n";
    out << "-----|------|--------------\n";
    for (const auto& entry : symbolTable) {
        out << entry.name << " | " << toString(entry.type) << " | " << entry.line << "\n";
    }
    return out.str();
}

int main() {
    try {
        string source = readFile("input.txt");
        vector<Token> tokens = lexSource(source);
        unique_ptr<ProgramNode> program = parseTokens(tokens);
        string astJson = program->toJson(0);
        writeFile("ast.json", astJson + "\n");

        vector<SymbolInfo> symbolTable = analyzeSemantics(program.get());
        writeFile("symbol_table.txt", formatSymbolTable(symbolTable));

        vector<string> tac = generateTAC(program.get());
        writeLines("output_tac.txt", tac);

        vector<string> optimized = optimizeTAC(tac);
        writeLines("optimized_tac.txt", optimized);

        std::cout << "Compilation completed successfully. Outputs generated:\n";
        std::cout << "  ast.json\n";
        std::cout << "  symbol_table.txt\n";
        std::cout << "  output_tac.txt\n";
        std::cout << "  optimized_tac.txt\n";
        return 0;
    } catch (const CompileError& error) {
        std::cerr << "Compiler error: " << error.what() << std::endl;
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Runtime error: " << error.what() << std::endl;
        return 2;
    }
}
