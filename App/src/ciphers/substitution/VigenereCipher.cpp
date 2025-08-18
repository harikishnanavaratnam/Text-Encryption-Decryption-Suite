#include "VigenereCipher.h"
#include <cctype>
#include <stdexcept>

namespace {
    std::string cleanKey(const std::string& key) {
        std::string cleaned;
        for (char c : key) {
            if (std::isalpha(c)) cleaned += std::toupper(c);
        }
        if (cleaned.empty()) throw std::invalid_argument("Vigenere key must be alphabetic.");
        return cleaned;
    }
}

std::string VigenereCipher::encrypt(const std::string& text, const std::string& key) {
    std::string k = cleanKey(key);
    std::string result;
    size_t j = 0;
    for (char c : text) {
        if (std::isupper(c)) {
            result += 'A' + (c - 'A' + (k[j % k.size()] - 'A')) % 26;
            ++j;
        } else if (std::islower(c)) {
            result += 'a' + (c - 'a' + (k[j % k.size()] - 'A')) % 26;
            ++j;
        } else {
            result += c;
        }
    }
    return result;
}

std::string VigenereCipher::decrypt(const std::string& text, const std::string& key) {
    std::string k = cleanKey(key);
    std::string result;
    size_t j = 0;
    for (char c : text) {
        if (std::isupper(c)) {
            result += 'A' + (c - 'A' - (k[j % k.size()] - 'A') + 26) % 26;
            ++j;
        } else if (std::islower(c)) {
            result += 'a' + (c - 'a' - (k[j % k.size()] - 'A') + 26) % 26;
            ++j;
        } else {
            result += c;
        }
    }
    return result;
} 