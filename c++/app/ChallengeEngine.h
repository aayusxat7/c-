#ifndef CHALLENGEENGINE_H
#define CHALLENGEENGINE_H

#include <string>
#include <vector>
#include <map>

struct Challenge {
    std::string question;
    std::string buggyCode;
    std::string expectedOutput;
    std::string solution;
    std::string hint1;
    std::string hint2;
    std::string concept;
    int attempts;
    bool solved;
};

class ChallengeEngine {
private:
    std::vector<Challenge> challenges;
    int currentChallengeIndex;
    std::string dataDirectory;

public:
    ChallengeEngine(const std::string& dataDir = "data/");
    
    // Load challenges from data directory for specific language
    bool loadChallenges(const std::string& language = "");
    Challenge getCurrentChallenge() const;
    bool nextChallenge();
    bool hasMoreChallenges() const;
    int getCurrentChallengeIndex() const;
    int getTotalChallenges() const;
    void resetProgress();
    
private:
    Challenge parseChallengeFile(const std::string& filename);
    std::string extractSection(const std::string& content, const std::string& section);
    std::vector<std::string> getChallengeFiles(const std::string& language = "") const;
};

#endif
