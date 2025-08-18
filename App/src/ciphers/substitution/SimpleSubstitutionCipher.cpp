#include "SimpleSubstitutionCipher.h"
#include <cctype>
#include <stdexcept>
#include <unordered_map>
#include <set>

namespace {
    std::string cleanKey(const std::string& key) {
        std::string k;
        for (char c : key) {
            if (std::isalpha(c)) k += std::toupper(c);
        }
        if (k.size() != 26) throw std::invalid_argument("Substitution key must be 26 letters.");
        std::set<char> unique(k.begin(), k.end());
        if (unique.size() != 26) throw std::invalid_argument("Substitution key must have unique letters.");
        return k;
    }
}

std::string SimpleSubstitutionCipher::encrypt(const std::string& text, const std::string& key) {
    std::string k = cleanKey(key);
    std::string result;
    for (char c : text) {
        if (std::isupper(c)) {
            result += k[c - 'A'];
        } else if (std::islower(c)) {
            result += std::tolower(k[c - 'a']);
        } else {
            result += c;
        }
    }
    return result;
}

std::string SimpleSubstitutionCipher::decrypt(const std::string& text, const std::string& key) {
    std::string k = cleanKey(key);
    std::unordered_map<char, char> rev;
    for (int i = 0; i < 26; ++i) {
        rev[k[i]] = 'A' + i;
        rev[std::tolower(k[i])] = 'a' + i;
    }
    std::string result;
    for (char c : text) {
        if (std::isupper(c) && rev.count(c)) {
            result += rev[c];
        } else if (std::islower(c) && rev.count(c)) {
            result += rev[c];
        } else {
            result += c;
        }
    }
    return result;
} 