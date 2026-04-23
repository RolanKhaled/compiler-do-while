#include "compiler.h"
#include <algorithm>

static const vector<string> relationalOps = {"<", ">", "<=", ">=", "==", "!="};

static string quoted(const string& text) {
    return '"' + escapeJson(text) + '"';
}

string DeclarationNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"Declaration\",\n";
    out << indentJson(indent + 1) << "\"type\": " << quoted(typeName) << ",\n";
    out << indentJson(indent + 1) << "\"identifiers\": [";
    for (size_t i = 0; i < identifiers.size(); ++i) {
        out << quoted(identifiers[i]);
        if (i + 1 < identifiers.size()) {
            out << ", ";
        }
    }
    out << "]\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string AssignmentNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"Assignment\",\n";
    out << indentJson(indent + 1) << "\"target\": " << quoted(name) << ",\n";
    out << indentJson(indent + 1) << "\"expression\":\n";
    out << expression->toJson(indent + 2) << "\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string ConditionNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"Condition\",\n";
    out << indentJson(indent + 1) << "\"operator\": " << quoted(op) << ",\n";
    out << indentJson(indent + 1) << "\"left\":\n";
    out << left->toJson(indent + 2) << ",\n";
    out << indentJson(indent + 1) << "\"right\":\n";
    out << right->toJson(indent + 2) << "\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string BlockNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"Block\",\n";
    out << indentJson(indent + 1) << "\"statements\": [\n";
    for (size_t i = 0; i < statements.size(); ++i) {
        out << statements[i]->toJson(indent + 2);
        if (i + 1 < statements.size()) {
            out << ",\n";
        } else {
            out << "\n";
        }
    }
    out << indentJson(indent + 1) << "]\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string DoWhileNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"DoWhile\",\n";
    out << indentJson(indent + 1) << "\"body\":\n";
    out << body->toJson(indent + 2) << ",\n";
    out << indentJson(indent + 1) << "\"condition\":\n";
    out << condition->toJson(indent + 2) << "\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string IdentifierNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"Identifier\",\n";
    out << indentJson(indent + 1) << "\"name\": " << quoted(name) << "\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string NumberNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"Number\",\n";
    out << indentJson(indent + 1) << "\"value\": " << quoted(text) << ",\n";
    out << indentJson(indent + 1) << "\"type\": " << quoted(toString(valueType)) << "\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string BinaryExprNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"BinaryExpression\",\n";
    out << indentJson(indent + 1) << "\"operator\": " << quoted(op) << ",\n";
    out << indentJson(indent + 1) << "\"left\":\n";
    out << left->toJson(indent + 2) << ",\n";
    out << indentJson(indent + 1) << "\"right\":\n";
    out << right->toJson(indent + 2) << "\n";
    out << indentJson(indent) << "}";
    return out.str();
}

string ProgramNode::toJson(int indent) const {
    ostringstream out;
    out << indentJson(indent) << "{\n";
    out << indentJson(indent + 1) << "\"node\": \"Program\",\n";
    out << indentJson(indent + 1) << "\"declarations\": [\n";
    for (size_t i = 0; i < declarations.size(); ++i) {
        out << declarations[i]->toJson(indent + 2);
        if (i + 1 < declarations.size()) {
            out << ",\n";
        } else {
            out << "\n";
        }
    }
    out << indentJson(indent + 1) << "],\n";
    out << indentJson(indent + 1) << "\"statements\": [\n";
    for (size_t i = 0; i < statements.size(); ++i) {
        out << statements[i]->toJson(indent + 2);
        if (i + 1 < statements.size()) {
            out << ",\n";
        } else {
            out << "\n";
        }
    }
    out << indentJson(indent + 1) << "]\n";
    out << indentJson(indent) << "}";
    return out.str();
}

static const Token& peekToken(const vector<Token>& tokens, size_t index, size_t offset = 0) {
    size_t position = index + offset;
    if (position >= tokens.size()) {
        return tokens.back();
    }
    return tokens[position];
}

static const Token& expectToken(const vector<Token>& tokens, size_t index, TokenType expectedType, const string& expectedValue) {
    const Token& token = peekToken(tokens, index);
    if (token.type != expectedType || (!expectedValue.empty() && token.text != expectedValue)) {
        throw CompileError(token.line, "Expected '" + expectedValue + "' but found '" + token.text + "'");
    }
    return token;
}

struct ParserState {
    const vector<Token>& tokens;
    size_t position;
    explicit ParserState(const vector<Token>& tokens_) : tokens(tokens_), position(0) {}

    const Token& current() const {
        return peekToken(tokens, position);
    }

    bool isAtEnd() const {
        return current().type == TokenType::EndOfFile;
    }

    const Token& consume() {
        const Token& token = current();
        if (!isAtEnd()) {
            position++;
        }
        return token;
    }

    bool match(TokenType type, const string& text = "") {
        if (current().type != type) {
            return false;
        }
        if (!text.empty() && current().text != text) {
            return false;
        }
        consume();
        return true;
    }
};

static bool isTypeKeyword(const Token& token) {
    return token.type == TokenType::Keyword && (token.text == "int" || token.text == "float");
}

static bool isRelationalToken(const Token& token) {
    return token.type == TokenType::Operator && std::find(relationalOps.begin(), relationalOps.end(), token.text) != relationalOps.end();
}

static unique_ptr<ExpressionNode> parseExpression(ParserState& state);
static unique_ptr<ExpressionNode> parseTerm(ParserState& state);
static unique_ptr<ExpressionNode> parseFactor(ParserState& state);

static vector<string> parseIdentifierList(ParserState& state) {
    vector<string> identifiers;
    const Token& idToken = expectToken(state.tokens, state.position, TokenType::Identifier, "");
    identifiers.push_back(idToken.text);
    state.consume();
    while (state.match(TokenType::Punctuation, ",")) {
        const Token& nextId = expectToken(state.tokens, state.position, TokenType::Identifier, "");
        identifiers.push_back(nextId.text);
        state.consume();
    }
    return identifiers;
}

static unique_ptr<ConditionNode> parseCondition(ParserState& state) {
    int startLine = state.current().line;
    unique_ptr<ExpressionNode> left = parseExpression(state);
    const Token& opToken = state.current();
    if (!isRelationalToken(opToken)) {
        throw CompileError(opToken.line, "Expected relational operator in condition");
    }
    string op = opToken.text;
    state.consume();
    unique_ptr<ExpressionNode> right = parseExpression(state);
    return std::make_unique<ConditionNode>(op, std::move(left), std::move(right), startLine);
}

static unique_ptr<StatementNode> parseStatement(ParserState& state);

static unique_ptr<StatementNode> parseStatement(ParserState& state) {
    const Token& token = state.current();
    if (token.type == TokenType::Identifier) {
        const string name = token.text;
        state.consume();
        expectToken(state.tokens, state.position, TokenType::Operator, "=");
        state.consume();
        auto expression = parseExpression(state);
        expectToken(state.tokens, state.position, TokenType::Punctuation, ";");
        state.consume();
        return std::make_unique<AssignmentNode>(name, std::move(expression), token.line);
    }
    if (token.type == TokenType::Keyword && token.text == "do") {
        state.consume();
        expectToken(state.tokens, state.position, TokenType::Punctuation, "{");
        // parse block explicitly
        const Token& openBrace = state.current();
        state.consume();
        auto block = std::make_unique<BlockNode>(openBrace.line);
        while (!state.isAtEnd() && !(state.current().type == TokenType::Punctuation && state.current().text == "}")) {
            block->statements.push_back(parseStatement(state));
        }
        expectToken(state.tokens, state.position, TokenType::Punctuation, "}");
        state.consume();
        expectToken(state.tokens, state.position, TokenType::Keyword, "while");
        state.consume();
        expectToken(state.tokens, state.position, TokenType::Punctuation, "(");
        state.consume();
        auto condition = parseCondition(state);
        expectToken(state.tokens, state.position, TokenType::Punctuation, ")");
        state.consume();
        expectToken(state.tokens, state.position, TokenType::Punctuation, ";");
        state.consume();
        return std::make_unique<DoWhileNode>(std::move(block), std::move(condition), token.line);
    }
    if (token.type == TokenType::Punctuation && token.text == "{") {
        state.consume();
        auto block = std::make_unique<BlockNode>(token.line);
        while (!state.isAtEnd() && !(state.current().type == TokenType::Punctuation && state.current().text == "}")) {
            block->statements.push_back(parseStatement(state));
        }
        expectToken(state.tokens, state.position, TokenType::Punctuation, "}");
        state.consume();
        return block;
    }
    throw CompileError(token.line, "Expected statement but found '" + token.text + "'");
}

static unique_ptr<ExpressionNode> parseExpression(ParserState& state) {
    auto left = parseTerm(state);
    while (state.current().type == TokenType::Operator && (state.current().text == "+" || state.current().text == "-")) {
        string op = state.current().text;
        state.consume();
        auto right = parseTerm(state);
        left = std::make_unique<BinaryExprNode>(op, std::move(left), std::move(right), left->line);
    }
    return left;
}

static unique_ptr<ExpressionNode> parseTerm(ParserState& state) {
    auto left = parseFactor(state);
    while (state.current().type == TokenType::Operator && (state.current().text == "*" || state.current().text == "/")) {
        string op = state.current().text;
        state.consume();
        auto right = parseFactor(state);
        left = std::make_unique<BinaryExprNode>(op, std::move(left), std::move(right), left->line);
    }
    return left;
}

static unique_ptr<ExpressionNode> parseFactor(ParserState& state) {
    const Token& token = state.current();
    if (token.type == TokenType::Identifier) {
        state.consume();
        return std::make_unique<IdentifierNode>(token.text, token.line);
    }
    if (token.type == TokenType::Number) {
        string text = token.text;
        ValueType type = (text.find('.') != string::npos) ? ValueType::Float : ValueType::Int;
        state.consume();
        return std::make_unique<NumberNode>(text, type, token.line);
    }
    if (token.type == TokenType::Punctuation && token.text == "(") {
        state.consume();
        auto expression = parseExpression(state);
        expectToken(state.tokens, state.position, TokenType::Punctuation, ")");
        state.consume();
        return expression;
    }
    throw CompileError(token.line, "Expected expression but found '" + token.text + "'");
}

unique_ptr<ProgramNode> parseTokens(const vector<Token>& tokens) {
    ParserState state(tokens);
    auto program = std::make_unique<ProgramNode>();

    while (!state.isAtEnd() && isTypeKeyword(state.current())) {
        const Token& typeToken = state.current();
        string typeName = typeToken.text;
        state.consume();
        vector<string> identifiers = parseIdentifierList(state);
        expectToken(state.tokens, state.position, TokenType::Punctuation, ";");
        state.consume();
        program->declarations.push_back(std::make_unique<DeclarationNode>(typeName, identifiers, typeToken.line));
    }

    while (!state.isAtEnd() && state.current().type != TokenType::EndOfFile) {
        program->statements.push_back(parseStatement(state));
    }

    return program;
}
