#include "SimpleXORCipher.h"
#include <stdexcept>

namespace {
    char parseKey(const std::string& key) {
        if (key.empty()) throw std::invalid_argument("XOR key required.");
        if (key.size() == 1) return key[0];
        try {
            int k = std::stoi(key);
            if (k < 0 || k > 255) throw std::invalid_argument("");
            return static_cast<char>(k);
        } catch (...) {
            throw std::invalid_argument("XOR key must be a single character or integer 0-255.");
        }
    }
}

std::string SimpleXORCipher::encrypt(const std::string& text, const std::string& key) {
    char k = parseKey(key);
    std::string result;
    for (char c : text) {
        result += c ^ k;
    }
    return result;
}

std::string SimpleXORCipher::decrypt(const std::string& text, const std::string& key) {
    return encrypt(text, key);
} 