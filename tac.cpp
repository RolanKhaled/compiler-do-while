#include "compiler.h"

struct TacGenerator {
    int tempCount = 0;
    int labelCount = 0;
    vector<string> code;

    string newTemp() {
        return "t" + std::to_string(++tempCount);
    }

    string newLabel() {
        return "L" + std::to_string(++labelCount);
    }

    string generateExpression(const ExpressionNode* expression) {
        if (const NumberNode* number = dynamic_cast<const NumberNode*>(expression)) {
            return number->text;
        }
        if (const IdentifierNode* identifier = dynamic_cast<const IdentifierNode*>(expression)) {
            return identifier->name;
        }
        if (const BinaryExprNode* binary = dynamic_cast<const BinaryExprNode*>(expression)) {
            string left = generateExpression(binary->left.get());
            string right = generateExpression(binary->right.get());
            string temp = newTemp();
            code.push_back(temp + " = " + left + " " + binary->op + " " + right);
            return temp;
        }
        throw CompileError(expression->line, "Unsupported expression type during TAC generation");
    }

    void generateStatement(const StatementNode* statement) {
        if (const AssignmentNode* assign = dynamic_cast<const AssignmentNode*>(statement)) {
            string source = generateExpression(assign->expression.get());
            code.push_back(assign->name + " = " + source);
            return;
        }
        if (const BlockNode* block = dynamic_cast<const BlockNode*>(statement)) {
            for (const auto& child : block->statements) {
                generateStatement(child.get());
            }
            return;
        }
        if (const DoWhileNode* loop = dynamic_cast<const DoWhileNode*>(statement)) {
            string startLabel = newLabel();
            code.push_back(startLabel + ":");
            for (const auto& child : loop->body->statements) {
                generateStatement(child.get());
            }
            string left = generateExpression(loop->condition->left.get());
            string right = generateExpression(loop->condition->right.get());
            code.push_back("if " + left + " " + loop->condition->op + " " + right + " goto " + startLabel);
            return;
        }
        throw CompileError(statement->line, "Unsupported statement type during TAC generation");
    }
};

vector<string> generateTAC(const ProgramNode* program) {
    TacGenerator generator;
    for (const auto& statement : program->statements) {
        generator.generateStatement(statement.get());
    }
    return generator.code;
}
