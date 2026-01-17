#include "LocalStorageManager.h"
#include <QJsonArray>
#include <QDateTime>
#include <QDebug>
#include <QCoreApplication>
#include <QDir>

LocalStorageManager::LocalStorageManager() {
    // True Portability: Store data in the application's executable directory
    QString appPath = QCoreApplication::applicationDirPath();
    storagePath = appPath.toStdString();
    credentialsFile = storagePath + "/user/credentials.json";
    sessionsFile = storagePath + "/user/sessions.json";
    
    // Ensure user directory exists
    QDir().mkpath(appPath + "/user");
    
    // Ensure data files exist
    loadData();
}

std::string LocalStorageManager::hashPassword(const std::string& password) {
    QString passwordHash = QCryptographicHash::hash(
        QString::fromStdString(password).toUtf8(), 
        QCryptographicHash::Sha256
    ).toHex();
    return passwordHash.toStdString();
}

std::string LocalStorageManager::getCurrentTimestamp() {
    return QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
}

bool LocalStorageManager::createUser(const std::string& username, const std::string& password, const std::string& email) {
    if (userExists(username)) {
        return false;
    }
    
    UserCredentials credentials;
    credentials.username = username;
    credentials.hashedPassword = hashPassword(password);
    credentials.email = email;
    credentials.createdDate = getCurrentTimestamp();
    credentials.lastLogin = getCurrentTimestamp();
    
    // Load existing credentials
    QFile file(QString::fromStdString(credentialsFile));
    QJsonObject credentialsObj;
    
    if (file.exists() && file.open(QIODevice::ReadOnly)) {
        credentialsObj = QJsonDocument::fromJson(file.readAll()).object();
        file.close();
    }
    
    // Add new user
    QJsonObject userObj;
    userObj["username"] = QString::fromStdString(credentials.username);
    userObj["hashedPassword"] = QString::fromStdString(credentials.hashedPassword);
    userObj["email"] = QString::fromStdString(credentials.email);
    userObj["createdDate"] = QString::fromStdString(credentials.createdDate);
    userObj["lastLogin"] = QString::fromStdString(credentials.lastLogin);
    
    credentialsObj[QString::fromStdString(username)] = userObj;
    
    // Save updated credentials
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(credentialsObj).toJson());
        file.close();
        return true;
    }
    
    return false;
}

bool LocalStorageManager::validateUser(const std::string& username, const std::string& password) {
    UserCredentials credentials = getUserCredentials(username);
    if (credentials.username.empty()) {
        return false;
    }
    
    return credentials.hashedPassword == hashPassword(password);
}

bool LocalStorageManager::userExists(const std::string& username) {
    UserCredentials credentials = getUserCredentials(username);
    return !credentials.username.empty();
}

std::vector<std::string> LocalStorageManager::getAllUsers() {
    std::vector<std::string> users;
    
    QFile file(QString::fromStdString(credentialsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return users;
    }
    
    QJsonObject credentialsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    for (auto it = credentialsObj.begin(); it != credentialsObj.end(); ++it) {
        users.push_back(it.key().toStdString());
    }
    
    return users;
}

UserCredentials LocalStorageManager::getUserCredentials(const std::string& username) {
    UserCredentials credentials;
    
    QFile file(QString::fromStdString(credentialsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return credentials;
    }
    
    QJsonObject credentialsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    QJsonObject userObj = credentialsObj[QString::fromStdString(username)].toObject();
    if (!userObj.isEmpty()) {
        credentials.username = userObj["username"].toString().toStdString();
        credentials.hashedPassword = userObj["hashedPassword"].toString().toStdString();
        credentials.email = userObj["email"].toString().toStdString();
        credentials.createdDate = userObj["createdDate"].toString().toStdString();
        credentials.lastLogin = userObj["lastLogin"].toString().toStdString();
    }
    
    return credentials;
}

bool LocalStorageManager::updateUserCredentials(const UserCredentials& credentials) {
    QFile file(QString::fromStdString(credentialsFile));
    QJsonObject credentialsObj;
    
    if (file.exists() && file.open(QIODevice::ReadOnly)) {
        credentialsObj = QJsonDocument::fromJson(file.readAll()).object();
        file.close();
    }
    
    QJsonObject userObj;
    userObj["username"] = QString::fromStdString(credentials.username);
    userObj["hashedPassword"] = QString::fromStdString(credentials.hashedPassword);
    userObj["email"] = QString::fromStdString(credentials.email);
    userObj["createdDate"] = QString::fromStdString(credentials.createdDate);
    userObj["lastLogin"] = QString::fromStdString(credentials.lastLogin);
    
    credentialsObj[QString::fromStdString(credentials.username)] = userObj;
    
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(credentialsObj).toJson());
        file.close();
        return true;
    }
    
    return false;
}

bool LocalStorageManager::deleteUser(const std::string& username) {
    QFile file(QString::fromStdString(credentialsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QJsonObject credentialsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    credentialsObj.remove(QString::fromStdString(username));
    
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(credentialsObj).toJson());
        file.close();
        return true;
    }
    
    return false;
}

std::string LocalStorageManager::createSession(const std::string& username) {
    QString sessionId = QCryptographicHash::hash(
        (QString::fromStdString(username) + QDateTime::currentDateTime().toString()).toUtf8(),
        QCryptographicHash::Sha256
    ).toHex();
    
    QFile file(QString::fromStdString(sessionsFile));
    QJsonObject sessionsObj;
    
    if (file.exists() && file.open(QIODevice::ReadOnly)) {
        sessionsObj = QJsonDocument::fromJson(file.readAll()).object();
        file.close();
    }
    
    QJsonObject sessionObj;
    sessionObj["username"] = QString::fromStdString(username);
    sessionObj["created"] = QDateTime::currentDateTime().toString();
    sessionObj["expires"] = QDateTime::currentDateTime().addDays(7).toString(); // 7 days expiry
    
    sessionsObj[sessionId] = sessionObj;
    
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(sessionsObj).toJson());
        file.close();
    }
    
    return sessionId.toStdString();
}

bool LocalStorageManager::validateSession(const std::string& sessionId) {
    QFile file(QString::fromStdString(sessionsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QJsonObject sessionsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    QJsonObject sessionObj = sessionsObj[QString::fromStdString(sessionId)].toObject();
    if (sessionObj.isEmpty()) {
        return false;
    }
    
    QDateTime expires = QDateTime::fromString(sessionObj["expires"].toString());
    return expires > QDateTime::currentDateTime();
}

std::string LocalStorageManager::getSessionUser(const std::string& sessionId) {
    QFile file(QString::fromStdString(sessionsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return "";
    }
    
    QJsonObject sessionsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    QJsonObject sessionObj = sessionsObj[QString::fromStdString(sessionId)].toObject();
    if (sessionObj.isEmpty()) {
        return "";
    }
    
    return sessionObj["username"].toString().toStdString();
}

std::string LocalStorageManager::getLastSessionUser() {
    QFile file(QString::fromStdString(sessionsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return "";
    }
    
    QJsonObject sessionsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    if (sessionsObj.isEmpty()) {
        return "";
    }
    
    // Find the most recently created session that is not expired
    QString lastUser = "";
    QDateTime latestTime;
    
    for (auto it = sessionsObj.begin(); it != sessionsObj.end(); ++it) {
        QJsonObject sessionObj = it.value().toObject();
        QDateTime created = QDateTime::fromString(sessionObj["created"].toString());
        QDateTime expires = QDateTime::fromString(sessionObj["expires"].toString());
        
        if (expires > QDateTime::currentDateTime()) {
            if (lastUser.isEmpty() || created > latestTime) {
                latestTime = created;
                lastUser = sessionObj["username"].toString();
            }
        }
    }
    
    return lastUser.toStdString();
}

void LocalStorageManager::invalidateSession(const std::string& sessionId) {
    QFile file(QString::fromStdString(sessionsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return;
    }
    
    QJsonObject sessionsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    sessionsObj.remove(QString::fromStdString(sessionId));
    
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(sessionsObj).toJson());
        file.close();
    }
}

void LocalStorageManager::cleanupExpiredSessions() {
    QFile file(QString::fromStdString(sessionsFile));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return;
    }
    
    QJsonObject sessionsObj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    
    QJsonObject::iterator it = sessionsObj.begin();
    while (it != sessionsObj.end()) {
        QJsonObject sessionObj = it.value().toObject();
        QDateTime expires = QDateTime::fromString(sessionObj["expires"].toString());
        
        if (expires <= QDateTime::currentDateTime()) {
            it = sessionsObj.erase(it);
        } else {
            ++it;
        }
    }
    
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(sessionsObj).toJson());
        file.close();
    }
}

bool LocalStorageManager::saveData() {
    // Data is automatically saved in each operation
    return true;
}

bool LocalStorageManager::loadData() {
    // Create empty files if they don't exist
    QFile credFile(QString::fromStdString(credentialsFile));
    if (!credFile.exists()) {
        if (credFile.open(QIODevice::WriteOnly)) {
            credFile.write(QJsonDocument(QJsonObject()).toJson());
            credFile.close();
        }
    }
    
    QFile sessFile(QString::fromStdString(sessionsFile));
    if (!sessFile.exists()) {
        if (sessFile.open(QIODevice::WriteOnly)) {
            sessFile.write(QJsonDocument(QJsonObject()).toJson());
            sessFile.close();
        }
    }
    
    cleanupExpiredSessions();
    return true;
}

void LocalStorageManager::clearAllData() {
    QFile::remove(QString::fromStdString(credentialsFile));
    QFile::remove(QString::fromStdString(sessionsFile));
    loadData();
}
