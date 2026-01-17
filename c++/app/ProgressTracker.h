#ifndef PROGRESSTRACKER_H
#define PROGRESSTRACKER_H

#include <string>
#include <vector>
#include <map>
#include <QDateTime>

struct ProgressEntry {
    int challengeIndex;
    std::string concept;
    int attempts;
    bool solved;
    std::string timestamp;
    std::string username;
    std::string language;
};

struct UserProfile {
    std::string username;
    std::string createdDate;
    std::string currentLanguage;
    int totalChallenges;
    int totalAttempts;
    int totalPoints; // Gamification: Total accumulated points
    std::map<std::string, int> conceptMastery;
    std::map<std::string, int> languageProgress;
};

struct LanguageInfo {
    std::string code;
    std::string name;
    std::string logoPath;
    std::string description;
    std::vector<std::string> concepts;
};

class ProgressTracker {
private:
    std::vector<ProgressEntry> progressHistory;
    std::map<std::string, int> conceptMastery;
    std::string progressFile;
    std::string usersFile;
    std::string currentUser;
    std::string currentLanguage;
    std::map<std::string, UserProfile> userProfiles;
    std::map<std::string, LanguageInfo> languages;

public:
    ProgressTracker(const std::string& userDir = "user/");
    
    bool loadProgress();
    bool saveProgress();
    void recordAttempt(int challengeIndex, const std::string& concept, int attempts, bool solved);
    std::vector<ProgressEntry> getProgressHistory() const;
    std::map<std::string, int> getConceptMastery() const;
    int getTotalSolved() const;
    int getTotalAttempts() const;

    void clearProgress();
    
    // Gamification methods
    void addPoints(int points);
    int getTotalPoints() const;
    
    // User profile methods
    bool createUser(const std::string& username);
    bool switchUser(const std::string& username);
    bool userExists(const std::string& username) const;
    std::string getCurrentUser() const;
    std::vector<std::string> getAllUsers() const;
    UserProfile getCurrentUserProfile() const;
    void loadUserProfiles();
    void saveUserProfiles();
    
    // Language methods
    void setCurrentLanguage(const std::string& language);
    std::string getCurrentLanguage() const;
    std::map<std::string, LanguageInfo> getAvailableLanguages() const;
    LanguageInfo getCurrentLanguageInfo() const;
    void initializeLanguages();
    std::string getLanguageExplanation(const std::string& concept) const;
    
private:
    std::string getCurrentTimestamp() const;
    std::string escapeCSV(const std::string& str) const;
    std::string unescapeCSV(const std::string& str) const;
    std::string getUsersFilePath() const;
    std::string getUserProgressFilePath(const std::string& username) const;
    void loadLanguageExplanations();
};

#endif
