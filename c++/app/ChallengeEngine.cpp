#include "ChallengeEngine.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <filesystem>

ChallengeEngine::ChallengeEngine(const std::string& dataDir) 
    : dataDirectory(dataDir), currentChallengeIndex(0) {
    
    // Auto-detect data directory if default doesn't exist
    if (!std::filesystem::exists(dataDirectory) || !std::filesystem::is_directory(dataDirectory)) {
        fprintf(stderr, "DEBUG: Default data dir '%s' not found or invalid.\n", dataDirectory.c_str());
        std::vector<std::string> searchPaths = {
            "./data/",              // Local data dir (build dir)
            "../data/",             // Parent data dir (source dir)
            "../../data/",          // Grandparent (nested build)
            "/usr/local/share/FailFirst/data/" // Installed
        };
        
        bool found = false;
        for (const auto& path : searchPaths) {
            if (std::filesystem::exists(path) && std::filesystem::is_directory(path)) {
                dataDirectory = path;
                fprintf(stderr, "DEBUG: Found data dir at '%s'\n", dataDirectory.c_str());
                found = true;
                break;
            }
        }
        if (!found) {
             fprintf(stderr, "CRITICAL ERROR: Could not find data directory in any search path!\n");
             // Fallback to current directory as last resort
             dataDirectory = "./";
        }
    } else {
        fprintf(stderr, "DEBUG: Using provided data dir '%s'\n", dataDirectory.c_str());
    }
}

bool ChallengeEngine::loadChallenges(const std::string& language) {
    challenges.clear();
    currentChallengeIndex = 0;
    
    fprintf(stderr, "DEBUG: Loading challenges for language '%s' from '%s'\n", language.c_str(), dataDirectory.c_str());
    
    std::vector<std::string> files = getChallengeFiles(language);
    fprintf(stderr, "DEBUG: Found %zu matching files.\n", files.size());
    std::sort(files.begin(), files.end());
    
    for (const auto& file : files) {
        Challenge challenge = parseChallengeFile(file);
        if (!challenge.question.empty()) {
            challenge.attempts = 0;
            challenge.solved = false;
            challenges.push_back(challenge);
        }
    }
    
    return !challenges.empty();
}

Challenge ChallengeEngine::getCurrentChallenge() const {
    if (currentChallengeIndex < challenges.size()) {
        return challenges[currentChallengeIndex];
    }
    return Challenge{};
}

bool ChallengeEngine::nextChallenge() {
    if (currentChallengeIndex < challenges.size() - 1) {
        currentChallengeIndex++;
        return true;
    }
    return false;
}

bool ChallengeEngine::hasMoreChallenges() const {
    return currentChallengeIndex < challenges.size() - 1;
}

int ChallengeEngine::getCurrentChallengeIndex() const {
    return currentChallengeIndex;
}

int ChallengeEngine::getTotalChallenges() const {
    return challenges.size();
}

void ChallengeEngine::resetProgress() {
    currentChallengeIndex = 0;
    for (auto& challenge : challenges) {
        challenge.attempts = 0;
        challenge.solved = false;
    }
}

Challenge ChallengeEngine::parseChallengeFile(const std::string& filename) {
    Challenge challenge;
    std::ifstream file(filename);
    if (!file.is_open()) {
        fprintf(stderr, "DEBUG: Failed to open file: %s\n", filename.c_str());
        return challenge;
    }
    
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    file.close();
    
    // Map of sections to find their positions
    std::map<std::string, size_t> positions;
    std::vector<std::string> headers = {
        "QUESTION", "BUGGY_CODE", "EXPECTED_OUTPUT", "SOLUTION", 
        "HINT1", "HINT2", "CONCEPT"
    };
    
    for (const auto& header : headers) {
        size_t pos = content.find(header);
        if (pos != std::string::npos) {
            positions[header] = pos;
        }
    }
    
    // Helper lambda to extract content between two headers
    auto extract = [&](const std::string& startHeader) -> std::string {
        if (positions.find(startHeader) == positions.end()) return "";
        
        size_t start = positions[startHeader] + startHeader.length();
        size_t end = std::string::npos;
        
        // Find the nearest next header
        for (const auto& pair : positions) {
            if (pair.second > positions[startHeader]) {
                if (end == std::string::npos || pair.second < end) {
                    end = pair.second;
                }
            }
        }
        
        if (end == std::string::npos) end = content.length();
        
        std::string extracted = content.substr(start, end - start);
        
        // Trim whitespace
        size_t first = extracted.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return ""; // All whitespace
        
        size_t last = extracted.find_last_not_of(" \t\r\n");
        return extracted.substr(first, (last - first + 1));
    };
    
    challenge.question = extract("QUESTION");
    challenge.buggyCode = extract("BUGGY_CODE");
    challenge.expectedOutput = extract("EXPECTED_OUTPUT");
    challenge.solution = extract("SOLUTION");
    challenge.hint1 = extract("HINT1");
    challenge.hint2 = extract("HINT2");
    challenge.concept = extract("CONCEPT");
    
    if (challenge.question.empty()) {
        fprintf(stderr, "DEBUG: Failed to parse QUESTION from %s\n", filename.c_str());
    }
    
    return challenge;
}

// Legacy extractSection removed as it's no longer used
std::string ChallengeEngine::extractSection(const std::string& content, const std::string& section) {
    return ""; 
}

std::vector<std::string> ChallengeEngine::getChallengeFiles(const std::string& language) const {
    std::vector<std::string> files;
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(dataDirectory)) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();
                
                // Filter by language prefix
                // e.g. "cpp_level1.txt" for language "cpp"
                
                bool match = false;
                if (language.empty()) {
                    // If no language specified, checking for ANY valid challenge file
                    // But we likely want to ignore non-challenge text files if any
                    // For now, accept all .txt files that look like challenges (levelX.txt or lang_levelX.txt)
                    match = (filename.find("level") != std::string::npos);
                } else {
                    std::string prefix = language + "_";
                    match = (filename.length() > prefix.length() && 
                             filename.substr(0, prefix.length()) == prefix);
                }
                
                if (match && filename.substr(filename.length() - 4) == ".txt") {
                    files.push_back(entry.path().string());
                }
            }
        }
    } catch (const std::filesystem::filesystem_error& e) {
        // Directory doesn't exist or can't be accessed
        fprintf(stderr, "Error searching data directory: %s\n", e.what());
    }
    
    return files;
}
