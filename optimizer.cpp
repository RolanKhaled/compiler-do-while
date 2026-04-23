#include "compiler.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <unordered_map>

using std::unordered_map;

static bool isNumberLiteral(const string& token) {
    if (token.empty()) {
        return false;
    }
    bool hasDot = false;
    for (char c : token) {
        if (c == '.') {
            if (hasDot) return false;
            hasDot = true;
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

static vector<string> splitTokens(const string& line) {
    vector<string> parts;
    std::istringstream reader(line);
    string token;
    while (reader >> token) {
        parts.push_back(token);
    }
    return parts;
}

static string joinTokens(const vector<string>& tokens) {
    ostringstream out;
    for (size_t i = 0; i < tokens.size(); ++i) {
        out << tokens[i];
        if (i + 1 < tokens.size()) {
            out << ' ';
        }
    }
    return out.str();
}

static bool isTemporary(const string& name) {
    return !name.empty() && name[0] == 't' && name.size() > 1 && std::all_of(name.begin() + 1, name.end(), [](char c) { return std::isdigit(static_cast<unsigned char>(c)); });
}

static string foldConstantOperation(const string& left, const string& op, const string& right) {
    double a = std::stod(left);
    double b = std::stod(right);
    double result = 0.0;
    if (op == "+") result = a + b;
    if (op == "-") result = a - b;
    if (op == "*") result = a * b;
    if (op == "/") {
        if (b == 0.0) {
            return "";
        }
        result = a / b;
    }
    if (std::floor(result) == result) {
        return std::to_string(static_cast<long long>(result));
    }
    ostringstream out;
    out.precision(8);
    out << std::fixed << result;
    string text = out.str();
    while (!text.empty() && text.back() == '0') {
        text.pop_back();
    }
    if (!text.empty() && text.back() == '.') {
        text.pop_back();
    }
    return text;
}

static string substituteOperand(const string& operand, const unordered_map<string, string>& replacements) {
    auto it = replacements.find(operand);
    return it != replacements.end() ? it->second : operand;
}

vector<string> optimizeTAC(const vector<string>& tac) {
    vector<string> optimized = tac;

    for (int pass = 0; pass < 3; ++pass) {
        unordered_map<string, string> replacement;
        vector<string> folded;

        for (const string& line : optimized) {
            vector<string> parts = splitTokens(line);
            if (parts.size() == 5 && parts[1] == "=" && isNumberLiteral(parts[2]) && (parts[3] == "+" || parts[3] == "-" || parts[3] == "*" || parts[3] == "/") && isNumberLiteral(parts[4])) {
                string constant = foldConstantOperation(parts[2], parts[3], parts[4]);
                if (!constant.empty()) {
                    folded.push_back(parts[0] + " = " + constant);
                    continue;
                }
            }
            if (parts.size() == 3 && parts[1] == "=") {
                string target = parts[0];
                string source = substituteOperand(parts[2], replacement);
                if (target != source && isTemporary(target) && !source.empty()) {
                    replacement[target] = source;
                }
                folded.push_back(target + " = " + source);
                continue;
            }
            for (size_t i = 0; i < parts.size(); ++i) {
                parts[i] = substituteOperand(parts[i], replacement);
            }
            folded.push_back(joinTokens(parts));
        }

        optimized = std::move(folded);
    }

    bool changed = true;
    while (changed) {
        changed = false;
        unordered_map<string, int> uses;
        for (const string& line : optimized) {
            vector<string> parts = splitTokens(line);
            if (parts.size() == 3 && parts[1] == "=") {
                if (isTemporary(parts[0])) {
                    // definition only
                }
                string operand = parts[2];
                if (isTemporary(operand)) {
                    uses[operand]++;
                }
            } else if (parts.size() == 7 && parts[0] == "if") {
                if (isTemporary(parts[1])) uses[parts[1]]++;
                if (isTemporary(parts[3])) uses[parts[3]]++;
            }
        }

        vector<string> cleaned;
        for (const string& line : optimized) {
            vector<string> parts = splitTokens(line);
            if (parts.size() == 3 && parts[1] == "=" && isTemporary(parts[0]) && uses[parts[0]] == 0) {
                changed = true;
                continue;
            }
            cleaned.push_back(line);
        }
        optimized = std::move(cleaned);
    }

    return optimized;
}
