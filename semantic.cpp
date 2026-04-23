#include "compiler.h"
#include <algorithm>

static ValueType combineArithmeticType(ValueType left, ValueType right) {
    if (!isNumericType(left) || !isNumericType(right)) {
        return ValueType::Invalid;
    }
    if (left == ValueType::Float || right == ValueType::Float) {
        return ValueType::Float;
    }
    return ValueType::Int;
}

static const SymbolInfo* lookupSymbol(const map<string, SymbolInfo>& table, const string& name) {
    auto it = table.find(name);
    return it == table.end() ? nullptr : &it->second;
}

static ValueType analyzeExpression(const ExpressionNode* expression, const map<string, SymbolInfo>& table) {
    if (const NumberNode* number = dynamic_cast<const NumberNode*>(expression)) {
        return number->valueType;
    }
    if (const IdentifierNode* identifier = dynamic_cast<const IdentifierNode*>(expression)) {
        const SymbolInfo* symbol = lookupSymbol(table, identifier->name);
        if (!symbol) {
            throw CompileError(identifier->line, "Undeclared variable '" + identifier->name + "'");
        }
        return symbol->type;
    }
    if (const BinaryExprNode* binary = dynamic_cast<const BinaryExprNode*>(expression)) {
        ValueType leftType = analyzeExpression(binary->left.get(), table);
        ValueType rightType = analyzeExpression(binary->right.get(), table);
        if (!isNumericType(leftType) || !isNumericType(rightType)) {
            throw CompileError(binary->line, "Invalid arithmetic operation with non-numeric operands");
        }
        return combineArithmeticType(leftType, rightType);
    }
    throw CompileError(expression->line, "Unknown expression type during semantic analysis");
}

static void analyzeStatement(const StatementNode* statement, const map<string, SymbolInfo>& table);

static void analyzeDoWhile(const DoWhileNode* loop, const map<string, SymbolInfo>& table) {
    for (const auto& statement : loop->body->statements) {
        analyzeStatement(statement.get(), table);
    }
    ValueType leftType = analyzeExpression(loop->condition->left.get(), table);
    ValueType rightType = analyzeExpression(loop->condition->right.get(), table);
    if (!isNumericType(leftType) || !isNumericType(rightType)) {
        throw CompileError(loop->condition->line, "Condition operands must be numeric");
    }
    if (leftType != rightType) {
        throw CompileError(loop->condition->line, "Condition operands must have matching types");
    }
}

static void analyzeStatement(const StatementNode* statement, const map<string, SymbolInfo>& table) {
    if (const AssignmentNode* assign = dynamic_cast<const AssignmentNode*>(statement)) {
        const SymbolInfo* symbol = lookupSymbol(table, assign->name);
        if (!symbol) {
            throw CompileError(assign->line, "Undeclared variable '" + assign->name + "' in assignment");
        }
        ValueType expressionType = analyzeExpression(assign->expression.get(), table);
        if (symbol->type != expressionType) {
            throw CompileError(assign->line, "Type mismatch: cannot assign " + toString(expressionType) + " to " + toString(symbol->type));
        }
        return;
    }
    if (const BlockNode* block = dynamic_cast<const BlockNode*>(statement)) {
        for (const auto& child : block->statements) {
            analyzeStatement(child.get(), table);
        }
        return;
    }
    if (const DoWhileNode* loop = dynamic_cast<const DoWhileNode*>(statement)) {
        analyzeDoWhile(loop, table);
        return;
    }
    throw CompileError(statement->line, "Unknown statement type during semantic analysis");
}

vector<SymbolInfo> analyzeSemantics(const ProgramNode* program) {
    map<string, SymbolInfo> symbolTable;
    vector<SymbolInfo> entries;

    for (const auto& declaration : program->declarations) {
        ValueType type = declaration->typeName == "int" ? ValueType::Int : ValueType::Float;
        for (const string& name : declaration->identifiers) {
            if (symbolTable.find(name) != symbolTable.end()) {
                throw CompileError(declaration->line, "Duplicate declaration of variable '" + name + "'");
            }
            SymbolInfo info{name, type, declaration->line};
            symbolTable[name] = info;
            entries.push_back(info);
        }
    }

    for (const auto& statement : program->statements) {
        analyzeStatement(statement.get(), symbolTable);
    }

    return entries;
}
