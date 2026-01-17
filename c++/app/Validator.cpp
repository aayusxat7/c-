#include "Validator.h"
#include <algorithm>
#include <cctype>
#include <sstream>

bool Validator::compareCode(const std::string& studentCode, const std::string& solutionCode) {
    std::string normalizedStudent = normalizeCode(studentCode);
    std::string normalizedSolution = normalizeCode(solutionCode);
    
    return normalizedStudent == normalizedSolution;
}

std::string Validator::normalizeCode(const std::string& code) {
    std::string normalized = code;
    
    normalized = trimWhitespace(normalized);
    normalized = removeExtraWhitespace(normalized);
    normalized = removeBlankLines(normalized);
    
    return normalized;
}

std::string Validator::trimWhitespace(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        return "";
    }
    
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::string Validator::removeExtraWhitespace(const std::string& str) {
    std::string result;
    bool inWhitespace = false;
    
    for (char c : str) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            if (!inWhitespace) {
                result += ' ';
                inWhitespace = true;
            }
        } else {
            result += c;
            inWhitespace = false;
        }
    }
    
    return result;
}

std::string Validator::removeBlankLines(const std::string& str) {
    std::string result;
    std::istringstream stream(str);
    std::string line;
    bool firstLine = true;
    
    while (std::getline(stream, line)) {
        std::string trimmed = trimWhitespace(line);
        if (!trimmed.empty()) {
            if (!firstLine) {
                result += '\n';
            }
            result += trimmed;
            firstLine = false;
        }
    }
    
    return result;
}
