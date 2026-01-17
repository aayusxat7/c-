#include "ProgressTracker.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <filesystem>
#include <QCoreApplication>
#include <QDir>

ProgressTracker::ProgressTracker(const std::string& userDir) 
    : progressFile(userDir + "progress.txt"), usersFile(userDir + "users.txt"), currentUser(""), currentLanguage("cpp") {
    
    // Ensure the relative user directory exists
    QString path = QCoreApplication::applicationDirPath() + "/" + QString::fromStdString(userDir);
    QDir().mkpath(path);
    
    initializeLanguages();
}

bool ProgressTracker::loadProgress() {
    loadUserProfiles();
    
    if (currentUser.empty()) {
        return false;
    }
    
    return switchUser(currentUser);
}

bool ProgressTracker::saveProgress() {
    if (currentUser.empty()) {
        return false;
    }
    
    // Save user profiles
    saveUserProfiles();
    
    // Save current user's progress
    std::filesystem::path filePath(getUserProgressFilePath(currentUser));
    std::filesystem::path dirPath = filePath.parent_path();
    
    if (!std::filesystem::exists(dirPath)) {
        std::filesystem::create_directories(dirPath);
    }
    
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    
    for (const auto& entry : progressHistory) {
        file << entry.challengeIndex << ","
             << escapeCSV(entry.concept) << ","
             << entry.attempts << ","
             << (entry.solved ? "1" : "0") << ","
             << escapeCSV(entry.timestamp) << ","
             << escapeCSV(entry.username) << ","
             << escapeCSV(entry.language) << "\n";
    }
    
    file.close();
    return true;
}

void ProgressTracker::recordAttempt(int challengeIndex, const std::string& concept, int attempts, bool solved) {
    ProgressEntry entry;
    entry.challengeIndex = challengeIndex;
    entry.concept = concept;
    entry.attempts = attempts;
    entry.solved = solved;
    entry.timestamp = getCurrentTimestamp();
    entry.username = currentUser;
    entry.language = currentLanguage;
    
    progressHistory.push_back(entry);
    
    if (solved) {
        conceptMastery[concept]++;
    }
    
    // Update user profile
    if (userProfiles.find(currentUser) != userProfiles.end()) {
        userProfiles[currentUser].totalChallenges += solved ? 1 : 0;
        userProfiles[currentUser].totalAttempts += attempts;
        userProfiles[currentUser].conceptMastery = conceptMastery;
        userProfiles[currentUser].languageProgress[currentLanguage] += solved ? 1 : 0;
        userProfiles[currentUser].currentLanguage = currentLanguage;
        // Points are updated immediately via addPoints, so no manual update needed here
    }
    
    saveProgress();
}

void ProgressTracker::addPoints(int points) {
    if (userProfiles.find(currentUser) != userProfiles.end()) {
        userProfiles[currentUser].totalPoints += points;
        saveUserProfiles();
    }
}

int ProgressTracker::getTotalPoints() const {
    if (userProfiles.find(currentUser) != userProfiles.end()) {
        return userProfiles.at(currentUser).totalPoints;
    }
    return 0;
}

std::vector<ProgressEntry> ProgressTracker::getProgressHistory() const {
    return progressHistory;
}

std::map<std::string, int> ProgressTracker::getConceptMastery() const {
    return conceptMastery;
}

int ProgressTracker::getTotalSolved() const {
    int count = 0;
    for (const auto& entry : progressHistory) {
        if (entry.solved) count++;
    }
    return count;
}

int ProgressTracker::getTotalAttempts() const {
    int total = 0;
    for (const auto& entry : progressHistory) {
        total += entry.attempts;
    }
    return total;
}

void ProgressTracker::clearProgress() {
    progressHistory.clear();
    conceptMastery.clear();
    saveProgress();
}

std::string ProgressTracker::getCurrentTimestamp() const {
    return QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
}

std::string ProgressTracker::getUsersFilePath() const {
    return usersFile;
}

std::string ProgressTracker::getUserProgressFilePath(const std::string& username) const {
    return "user/" + username + "_progress.txt";
}

bool ProgressTracker::createUser(const std::string& username) {
    if (userExists(username)) {
        return false;
    }
    
    UserProfile profile;
    profile.username = username;
    profile.createdDate = getCurrentTimestamp();
    profile.totalChallenges = 0;
    profile.totalAttempts = 0;
    profile.totalPoints = 0; // Initialize points
    profile.currentLanguage = currentLanguage;
    
    userProfiles[username] = profile;
    currentUser = username;
    
    // Create user progress file
    std::filesystem::path filePath(getUserProgressFilePath(username));
    std::filesystem::path dirPath = filePath.parent_path();
    
    if (!std::filesystem::exists(dirPath)) {
        std::filesystem::create_directories(dirPath);
    }
    
    std::ofstream file(filePath);
    file.close();
    
    saveUserProfiles();
    return true;
}

bool ProgressTracker::switchUser(const std::string& username) {
    if (!userExists(username)) {
        return false;
    }
    
    // Save current user's progress first
    if (!currentUser.empty()) {
        saveProgress();
    }
    
    // Switch to new user
    currentUser = username;
    progressHistory.clear();
    conceptMastery.clear();
    
    // Load new user's progress
    std::ifstream file(getUserProgressFilePath(username));
    if (!file.is_open()) {
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::istringstream iss(line);
        std::string field;
        std::vector<std::string> fields;
        
        while (std::getline(iss, field, ',')) {
            fields.push_back(unescapeCSV(field));
        }
        
        if (fields.size() >= 5) {
            ProgressEntry entry;
            entry.challengeIndex = std::stoi(fields[0]);
            entry.concept = fields[1];
            entry.attempts = std::stoi(fields[2]);
            entry.solved = (fields[3] == "1");
            entry.timestamp = fields[4];
            if (fields.size() > 5) {
                entry.username = fields[5];
            }
            if (fields.size() > 6) {
                entry.language = fields[6];
            }
            
            progressHistory.push_back(entry);
            
            if (entry.solved) {
                conceptMastery[entry.concept]++;
            }
        }
    }
    
    file.close();
    return true;
}

bool ProgressTracker::userExists(const std::string& username) const {
    return userProfiles.find(username) != userProfiles.end();
}

std::string ProgressTracker::getCurrentUser() const {
    return currentUser;
}

std::vector<std::string> ProgressTracker::getAllUsers() const {
    std::vector<std::string> users;
    for (const auto& pair : userProfiles) {
        users.push_back(pair.first);
    }
    return users;
}

UserProfile ProgressTracker::getCurrentUserProfile() const {
    if (userProfiles.find(currentUser) != userProfiles.end()) {
        return userProfiles.at(currentUser);
    }
    return UserProfile{};
}

void ProgressTracker::loadUserProfiles() {
    userProfiles.clear();
    
    std::ifstream file(usersFile);
    if (!file.is_open()) {
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::istringstream iss(line);
        std::string field;
        std::vector<std::string> fields;
        
        while (std::getline(iss, field, ',')) {
            fields.push_back(unescapeCSV(field));
        }
        
        if (fields.size() >= 3) {
            UserProfile profile;
            profile.username = fields[0];
            profile.createdDate = fields[1];
            profile.totalChallenges = std::stoi(fields[2]);
            if (fields.size() > 3) {
                profile.totalAttempts = std::stoi(fields[3]);
            }
            if (fields.size() > 4) {
                 // Check if field[4] is a number (points) or string (language)
                 // This handles legacy data where field 4 was language
                 // New format: username,date,challenges,attempts,points,language
                 if (std::all_of(fields[4].begin(), fields[4].end(), ::isdigit)) {
                     profile.totalPoints = std::stoi(fields[4]);
                     if (fields.size() > 5) profile.currentLanguage = fields[5];
                 } else {
                     profile.totalPoints = 0;
                     profile.currentLanguage = fields[4];
                 }
            } else {
                profile.totalPoints = 0;
            }
            
            userProfiles[profile.username] = profile;
        }
    }
    
    file.close();
}

void ProgressTracker::saveUserProfiles() {
    std::filesystem::path filePath(usersFile);
    std::filesystem::path dirPath = filePath.parent_path();
    
    if (!std::filesystem::exists(dirPath)) {
        std::filesystem::create_directories(dirPath);
    }
    
    std::ofstream file(usersFile);
    if (!file.is_open()) {
        return;
    }
    
    for (const auto& pair : userProfiles) {
        const UserProfile& profile = pair.second;
        file << escapeCSV(profile.username) << ","
             << escapeCSV(profile.createdDate) << ","
             << profile.totalChallenges << ","
             << profile.totalAttempts << ","
             << profile.totalPoints << ","
             << escapeCSV(profile.currentLanguage) << "\n";
    }
    
    file.close();
}

std::string ProgressTracker::escapeCSV(const std::string& str) const {
    std::string result = str;
    if (str.find(',') != std::string::npos || str.find('"') != std::string::npos || str.find('\n') != std::string::npos) {
        result = "\"" + str + "\"";
        size_t pos = 0;
        while ((pos = result.find("\"", pos)) != std::string::npos) {
            result.replace(pos, 1, "\"\"");
            pos += 2;
        }
    }
    return result;
}

std::string ProgressTracker::unescapeCSV(const std::string& str) const {
    if (str.length() >= 2 && str.front() == '"' && str.back() == '"') {
        std::string result = str.substr(1, str.length() - 2);
        size_t pos = 0;
        while ((pos = result.find("\"\"", pos)) != std::string::npos) {
            result.replace(pos, 2, "\"");
            pos += 1;
        }
        return result;
    }
    return str;
}

// Language methods
void ProgressTracker::setCurrentLanguage(const std::string& language) {
    currentLanguage = language;
    if (!currentUser.empty() && userProfiles.find(currentUser) != userProfiles.end()) {
        userProfiles[currentUser].currentLanguage = language;
        saveUserProfiles();
    }
}

std::string ProgressTracker::getCurrentLanguage() const {
    return currentLanguage;
}

std::map<std::string, LanguageInfo> ProgressTracker::getAvailableLanguages() const {
    return languages;
}

LanguageInfo ProgressTracker::getCurrentLanguageInfo() const {
    if (languages.find(currentLanguage) != languages.end()) {
        return languages.at(currentLanguage);
    }
    return LanguageInfo{};
}

void ProgressTracker::initializeLanguages() {
    // C++
    LanguageInfo cpp;
    cpp.code = "cpp";
    cpp.name = "C++";
    cpp.logoPath = "logos/cpp.png";
    cpp.description = "High-performance systems programming language";
    cpp.concepts = {"variables", "functions", "classes", "pointers", "templates"};
    languages["cpp"] = cpp;
    
    // Python
    LanguageInfo python;
    python.code = "python";
    python.name = "Python";
    python.logoPath = "logos/python.png";
    python.description = "Versatile, easy-to-learn programming language";
    python.concepts = {"variables", "functions", "classes", "lists", "dictionaries"};
    languages["python"] = python;
    
    // JavaScript
    LanguageInfo javascript;
    javascript.code = "javascript";
    javascript.name = "JavaScript";
    javascript.logoPath = "logos/javascript.png";
    javascript.description = "Language of the web for interactive applications";
    javascript.concepts = {"variables", "functions", "objects", "arrays", "promises"};
    languages["javascript"] = javascript;
    
    // Java
    LanguageInfo java;
    java.code = "java";
    java.name = "Java";
    java.logoPath = "logos/java.png";
    java.description = "Object-oriented language for enterprise applications";
    java.concepts = {"variables", "methods", "classes", "interfaces", "inheritance"};
    languages["java"] = java;
    
    // C#
    LanguageInfo csharp;
    csharp.code = "csharp";
    csharp.name = "C#";
    csharp.logoPath = "logos/csharp.png";
    csharp.description = "Microsoft's modern object-oriented language";
    csharp.concepts = {"variables", "methods", "classes", "properties", "delegates"};
    languages["csharp"] = csharp;
    
    // Go
    LanguageInfo go;
    go.code = "go";
    go.name = "Go";
    go.logoPath = "logos/go.png";
    go.description = "Simple, efficient language for concurrent programming";
    go.concepts = {"variables", "functions", "structs", "goroutines", "channels"};
    languages["go"] = go;
    
    // Rust
    LanguageInfo rust;
    rust.code = "rust";
    rust.name = "Rust";
    rust.logoPath = "logos/rust.png";
    rust.description = "Systems language focused on memory safety";
    rust.concepts = {"variables", "functions", "structs", "traits", "ownership"};
    languages["rust"] = rust;
    
    // Swift
    LanguageInfo swift;
    swift.code = "swift";
    swift.name = "Swift";
    swift.logoPath = "logos/swift.png";
    swift.description = "Apple's modern language for iOS and macOS development";
    swift.concepts = {"variables", "functions", "classes", "structs", "protocols"};
    languages["swift"] = swift;
}

std::string ProgressTracker::getLanguageExplanation(const std::string& concept) const {
    if (currentLanguage == "cpp") {
        if (concept == "variables") {
            return "C++ Variables:\n\nVariables in C++ are named storage locations. You must declare the type before use:\n\nint age = 25;\nstring name = \"John\";\ndouble price = 99.99;\n\nC++ is statically typed, so the type cannot change after declaration.";
        } else if (concept == "functions") {
            return "C++ Functions:\n\nFunctions are reusable blocks of code that perform specific tasks:\n\nint add(int a, int b) {\n    return a + b;\n}\n\nFunctions must have a return type and can take parameters. Use them to organize your code.";
        } else if (concept == "classes") {
            return "C++ Classes:\n\nClasses are blueprints for objects that bundle data and functions:\n\nclass Car {\nprivate:\n    string model;\npublic:\n    void start() { /* ... */ }\n};\n\nClasses support encapsulation, inheritance, and polymorphism.";
        } else if (concept == "pointers") {
            return "C++ Pointers:\n\nPointers store memory addresses of variables:\n\nint x = 10;\nint* ptr = &x; // ptr points to x\n\nPointers enable dynamic memory allocation and efficient data manipulation. Always initialize pointers and handle memory carefully.";
        } else if (concept == "templates") {
            return "C++ Templates:\n\nTemplates enable generic programming:\n\ntemplate<typename T>\nT max(T a, T b) {\n    return (a > b) ? a : b;\n}\n\nTemplates allow functions and classes to work with any data type, providing code reuse and type safety.";
        }
    } else if (currentLanguage == "python") {
        if (concept == "variables") {
            return "Python Variables:\n\nPython variables are dynamically typed - no need to declare types:\n\nage = 25\nname = \"John\"\nprice = 99.99\n\nPython automatically determines the type. Variables can reference different types throughout the program.";
        } else if (concept == "functions") {
            return "Python Functions:\n\nFunctions are defined using the 'def' keyword:\n\ndef add(a, b):\n    return a + b\n\nPython functions can return multiple values and have default parameters. Use docstrings to document your functions.";
        } else if (concept == "classes") {
            return "Python Classes:\n\nClasses define objects with attributes and methods:\n\nclass Car:\n    def __init__(self, model):\n        self.model = model\n    \n    def start(self):\n        pass\n\nPython uses 'self' to refer to instance variables and methods.";
        } else if (concept == "lists") {
            return "Python Lists:\n\nLists are ordered, mutable collections:\n\nnumbers = [1, 2, 3, 4, 5]\nfruits = [\"apple\", \"banana\", \"orange\"]\n\nLists support indexing, slicing, and various methods like append(), remove(), and sort(). They can contain mixed types.";
        } else if (concept == "dictionaries") {
            return "Python Dictionaries:\n\nDictionaries store key-value pairs:\n\nperson = {\n    \"name\": \"John\",\n    \"age\": 25,\n    \"city\": \"New York\"\n}\n\nDictionaries provide fast lookups using keys. Keys must be immutable types like strings or numbers.";
        }
    } else if (currentLanguage == "javascript") {
        if (concept == "variables") {
            return "JavaScript Variables:\n\nJavaScript has three variable declarations:\n\nlet age = 25; // block-scoped, reassignable\nconst name = \"John\"; // block-scoped, constant\nvar old = \"legacy\"; // function-scoped, avoid\n\nJavaScript is dynamically typed with automatic type conversion.";
        } else if (concept == "functions") {
            return "JavaScript Functions:\n\nFunctions are first-class citizens:\n\nfunction add(a, b) {\n    return a + b;\n}\n\nconst multiply = (a, b) => a * b; // arrow function\n\nFunctions can be assigned to variables, passed as arguments, and returned from other functions.";
        } else if (concept == "objects") {
            return "JavaScript Objects:\n\nObjects are collections of key-value pairs:\n\nconst person = {\n    name: \"John\",\n    age: 25,\n    greet() {\n        return `Hello, I'm ${this.name}`;\n    }\n};\n\nObjects can have properties and methods. Use dot notation or bracket notation to access properties.";
        } else if (concept == "arrays") {
            return "JavaScript Arrays:\n\nArrays are ordered lists that can hold different types:\n\nconst numbers = [1, 2, 3, 4, 5];\nconst mixed = [1, \"hello\", true, null];\n\nArrays have methods like map(), filter(), reduce(), and forEach(). They are zero-indexed and dynamic.";
        } else if (concept == "promises") {
            return "JavaScript Promises:\n\nPromises handle asynchronous operations:\n\nfetch('/api/data')\n    .then(response => response.json())\n    .then(data => console.log(data))\n    .catch(error => console.error(error));\n\nPromises represent values that may be available now, later, or never. Use async/await for cleaner syntax.";
        }
    }
    
    return "Concept explanation not available for this language and concept.";
}
