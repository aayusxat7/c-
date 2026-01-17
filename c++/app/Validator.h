#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>

class Validator {
public:
    static bool compareCode(const std::string& studentCode, const std::string& solutionCode);
    
private:
    static std::string normalizeCode(const std::string& code);
    static std::string trimWhitespace(const std::string& str);
    static std::string removeExtraWhitespace(const std::string& str);
    static std::string removeBlankLines(const std::string& str);
};

#endif
