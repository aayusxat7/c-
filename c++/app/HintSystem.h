#ifndef HINTSYSTEM_H
#define HINTSYSTEM_H

#include <string>

class HintSystem {
private:
    int attempts;
    std::string hint1;
    std::string hint2;
    bool hint1Shown;
    bool hint2Shown;

public:
    HintSystem();
    
    void setHints(const std::string& h1, const std::string& h2);
    void incrementAttempts();
    int getAttempts() const;
    bool shouldShowHint1() const;
    bool shouldShowHint2() const;
    std::string getCurrentHint() const;
    void reset();
    std::string getHint1() const;
    std::string getHint2() const;
};

#endif
