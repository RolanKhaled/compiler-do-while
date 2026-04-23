#ifndef COMPILER_H
#define COMPILER_H

#include <exception>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using std::map;
using std::ostringstream;
using std::string;
using std::unique_ptr;
using std::vector;

enum class TokenType {
    Keyword,
    Identifier,
    Number,
    Operator,
    Punctuation,
    EndOfFile
};

enum class ValueType {
    Int,
    Float,
    Invalid
};

inline string toString(ValueType type) {
    switch (type) {
        case ValueType::Int: return "int";
        case ValueType::Float: return "float";
        default: return "invalid";
    }
}

inline bool isNumericType(ValueType type) {
    return type == ValueType::Int || type == ValueType::Float;
}

inline string escapeJson(const string& text) {
    string result;
    for (char c : text) {
        switch (c) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\b': result += "\\b"; break;
            case '\f': result += "\\f"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default: result += c; break;
        }
    }
    return result;
}

inline string indentJson(int level) {
    return string(level * 2, ' ');
}

struct CompileError : public std::runtime_error {
    int line;
    CompileError(int line_, const string& message)
        : std::runtime_error("Line " + std::to_string(line_) + ": " + message), line(line_) {}
};

struct Token {
    TokenType type;
    string text;
    int line;
};

struct ASTNode {
    int line;
    explicit ASTNode(int line_ = 0) : line(line_) {}
    virtual ~ASTNode() = default;
    virtual string toJson(int indent = 0) const = 0;
};

struct ExpressionNode : public ASTNode {
    using ASTNode::ASTNode;
};

struct StatementNode : public ASTNode {
    using ASTNode::ASTNode;
};

struct DeclarationNode : public ASTNode {
    string typeName;
    vector<string> identifiers;
    DeclarationNode(const string& typeName_, const vector<string>& ids, int line_)
        : ASTNode(line_), typeName(typeName_), identifiers(ids) {}
    string toJson(int indent = 0) const override;
};

struct AssignmentNode : public StatementNode {
    string name;
    unique_ptr<ExpressionNode> expression;
    AssignmentNode(const string& name_, unique_ptr<ExpressionNode> expr, int line_)
        : StatementNode(line_), name(name_), expression(std::move(expr)) {}
    string toJson(int indent = 0) const override;
};

struct ConditionNode : public ASTNode {
    string op;
    unique_ptr<ExpressionNode> left;
    unique_ptr<ExpressionNode> right;
    ConditionNode(const string& op_, unique_ptr<ExpressionNode> left_, unique_ptr<ExpressionNode> right_, int line_)
        : ASTNode(line_), op(op_), left(std::move(left_)), right(std::move(right_)) {}
    string toJson(int indent = 0) const override;
};

struct BlockNode : public StatementNode {
    vector<unique_ptr<StatementNode>> statements;
    explicit BlockNode(int line_) : StatementNode(line_) {}
    string toJson(int indent = 0) const override;
};

struct DoWhileNode : public StatementNode {
    unique_ptr<BlockNode> body;
    unique_ptr<ConditionNode> condition;
    DoWhileNode(unique_ptr<BlockNode> body_, unique_ptr<ConditionNode> condition_, int line_)
        : StatementNode(line_), body(std::move(body_)), condition(std::move(condition_)) {}
    string toJson(int indent = 0) const override;
};

struct IdentifierNode : public ExpressionNode {
    string name;
    IdentifierNode(const string& name_, int line_) : ExpressionNode(line_), name(name_) {}
    string toJson(int indent = 0) const override;
};

struct NumberNode : public ExpressionNode {
    string text;
    ValueType valueType;
    NumberNode(const string& text_, ValueType valueType_, int line_)
        : ExpressionNode(line_), text(text_), valueType(valueType_) {}
    string toJson(int indent = 0) const override;
};

struct BinaryExprNode : public ExpressionNode {
    string op;
    unique_ptr<ExpressionNode> left;
    unique_ptr<ExpressionNode> right;
    BinaryExprNode(const string& op_, unique_ptr<ExpressionNode> left_, unique_ptr<ExpressionNode> right_, int line_)
        : ExpressionNode(line_), op(op_), left(std::move(left_)), right(std::move(right_)) {}
    string toJson(int indent = 0) const override;
};

struct ProgramNode : public ASTNode {
    vector<unique_ptr<DeclarationNode>> declarations;
    vector<unique_ptr<StatementNode>> statements;
    ProgramNode() : ASTNode(1) {}
    string toJson(int indent = 0) const override;
};

struct SymbolInfo {
    string name;
    ValueType type;
    int line;
};

vector<Token> lexSource(const string& source);
unique_ptr<ProgramNode> parseTokens(const vector<Token>& tokens);
vector<SymbolInfo> analyzeSemantics(const ProgramNode* program);
vector<string> generateTAC(const ProgramNode* program);
vector<string> optimizeTAC(const vector<string>& tac);

#endif // COMPILER_H
