#ifndef LOCALSTORAGEMANAGER_H
#define LOCALSTORAGEMANAGER_H

#include <string>
#include <map>
#include <vector>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QCryptographicHash>

struct UserCredentials {
    std::string username;
    std::string hashedPassword;
    std::string email;
    std::string createdDate;
    std::string lastLogin;
};

class LocalStorageManager {
private:
    std::string storagePath;
    std::string credentialsFile;
    std::string sessionsFile;
    
    std::string hashPassword(const std::string& password);
    
public:
    LocalStorageManager();
    
    // User management
    bool createUser(const std::string& username, const std::string& password, const std::string& email = "");
    bool validateUser(const std::string& username, const std::string& password);
    bool userExists(const std::string& username);
    std::vector<std::string> getAllUsers();
    UserCredentials getUserCredentials(const std::string& username);
    bool updateUserCredentials(const UserCredentials& credentials);
    bool deleteUser(const std::string& username);
    
    // Session management
    std::string createSession(const std::string& username);
    bool validateSession(const std::string& sessionId);
    std::string getSessionUser(const std::string& sessionId);
    std::string getLastSessionUser(); // New: Get most recent valid session user
    void invalidateSession(const std::string& sessionId);
    void cleanupExpiredSessions();
    
    // Security
    void encryptData(const std::string& data, const std::string& key);
    std::string decryptData(const std::string& encryptedData, const std::string& key);
    
    // Data persistence
    bool saveData();
    bool loadData();
    void clearAllData();
    
    // Utility
    std::string getCurrentTimestamp();

};

#endif // LOCALSTORAGEMANAGER_H
