#include "RailFenceCipher.h"
#include <vector>
#include <stdexcept>
#include <cctype>

namespace {
    int parseKey(const std::string& key) {
        try {
            int rails = std::stoi(key);
            if (rails <= 0) throw std::invalid_argument("");
            return rails;
        } catch (...) {
            throw std::invalid_argument("Rail Fence key must be a positive integer.");
        }
    }
}

std::string RailFenceCipher::encrypt(const std::string& text, const std::string& key) {
    int rails = parseKey(key);
    if (static_cast<size_t>(rails) >= text.length()) {
        return text;
    }
    
    std::vector<std::string> railStrings(rails);
    int currentRail = 0;
    int direction = 1;
    
    for (char c : text) {
        railStrings[currentRail] += c;
        currentRail += direction;
        
        if (currentRail == rails - 1) {
            direction = -1;
        } else if (currentRail == 0) {
            direction = 1;
        }
    }
    
    std::string result;
    for (const std::string& rail : railStrings) {
        result += rail;
    }
    return result;
}

std::string RailFenceCipher::decrypt(const std::string& text, const std::string& key) {
    int rails = parseKey(key);
    if (static_cast<size_t>(rails) >= text.length()) {
        return text;
    }
    
    std::vector<int> railLengths(rails, 0);
    int currentRail = 0;
    int direction = 1;
    
    for (size_t i = 0; i < text.length(); ++i) {
        railLengths[currentRail]++;
        currentRail += direction;
        
        if (currentRail == rails - 1) {
            direction = -1;
        } else if (currentRail == 0) {
            direction = 1;
        }
    }
    
    std::vector<int> railStarts(rails);
    railStarts[0] = 0;
    for (int i = 1; i < rails; ++i) {
        railStarts[i] = railStarts[i-1] + railLengths[i-1];
    }
    
    std::vector<std::string> railStrings(rails);
    for (int i = 0; i < rails; ++i) {
        railStrings[i] = text.substr(railStarts[i], railLengths[i]);
    }
    
    std::string result;
    std::vector<int> railIndices(rails, 0);
    currentRail = 0;
    direction = 1;
    
    for (size_t i = 0; i < text.length(); ++i) {
        if (static_cast<size_t>(railIndices[currentRail]) < railStrings[currentRail].length()) {
            result += railStrings[currentRail][railIndices[currentRail]++];
        }
        currentRail += direction;
        
        if (currentRail == rails - 1) {
            direction = -1;
        } else if (currentRail == 0) {
            direction = 1;
        }
    }
    
    return result;
} 