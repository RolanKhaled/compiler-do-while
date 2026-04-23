#include "compiler.h"
#include <cctype>

static bool isIdentifierStart(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

static bool isIdentifierPart(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

static bool isKeyword(const string& text) {
    return text == "int" || text == "float" || text == "do" || text == "while";
}

static bool isRelationalOperator(const string& text) {
    return text == "<" || text == ">" || text == "<=" || text == ">=" || text == "==" || text == "!=";
}

static Token makeToken(TokenType type, const string& text, int line) {
    return Token{type, text, line};
}

vector<Token> lexSource(const string& source) {
    vector<Token> tokens;
    int line = 1;
    size_t length = source.size();
    size_t i = 0;

    while (i < length) {
        char current = source[i];

        if (current == '\n') {
            line++;
            i++;
            continue;
        }

        if (std::isspace(static_cast<unsigned char>(current))) {
            i++;
            continue;
        }

        if (current == '/' && i + 1 < length && source[i + 1] == '/') {
            i += 2;
            while (i < length && source[i] != '\n') {
                i++;
            }
            continue;
        }

        if (current == '/' && i + 1 < length && source[i + 1] == '*') {
            i += 2;
            while (i + 1 < length && !(source[i] == '*' && source[i + 1] == '/')) {
                if (source[i] == '\n') {
                    line++;
                }
                i++;
            }
            if (i + 1 >= length) {
                throw CompileError(line, "Unterminated block comment");
            }
            i += 2;
            continue;
        }

        if (isIdentifierStart(current)) {
            size_t start = i;
            i++;
            while (i < length && isIdentifierPart(source[i])) {
                i++;
            }
            string text = source.substr(start, i - start);
            TokenType type = isKeyword(text) ? TokenType::Keyword : TokenType::Identifier;
            tokens.push_back(makeToken(type, text, line));
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(current))) {
            size_t start = i;
            bool hasDot = false;
            while (i < length && (std::isdigit(static_cast<unsigned char>(source[i])) || source[i] == '.')) {
                if (source[i] == '.') {
                    if (hasDot) {
                        throw CompileError(line, "Malformed numeric literal");
                    }
                    hasDot = true;
                }
                i++;
            }
            string text = source.substr(start, i - start);
            if (text.back() == '.') {
                throw CompileError(line, "Malformed numeric literal");
            }
            tokens.push_back(makeToken(TokenType::Number, text, line));
            continue;
        }

        if (current == '=' || current == '!' || current == '<' || current == '>') {
            if (i + 1 < length && source[i + 1] == '=') {
                string op = source.substr(i, 2);
                if (isRelationalOperator(op)) {
                    tokens.push_back(makeToken(TokenType::Operator, op, line));
                    i += 2;
                    continue;
                }
            }
            string single(1, current);
            if (current == '=' || current == '<' || current == '>') {
                tokens.push_back(makeToken(TokenType::Operator, single, line));
                i++;
                continue;
            }
        }

        if (current == '+' || current == '-' || current == '*' || current == '/') {
            tokens.push_back(makeToken(TokenType::Operator, string(1, current), line));
            i++;
            continue;
        }

        const string punctuations = ";,(){}";
        if (punctuations.find(current) != string::npos) {
            tokens.push_back(makeToken(TokenType::Punctuation, string(1, current), line));
            i++;
            continue;
        }

        throw CompileError(line, string("Unexpected character: '") + current + "'");
    }

    tokens.push_back(makeToken(TokenType::EndOfFile, "<EOF>", line));
    return tokens;
}
