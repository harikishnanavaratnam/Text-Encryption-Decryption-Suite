#include "CaesarCipher.h"
#include <cctype>
#include <stdexcept>

namespace {
    int parseKey(const std::string& key) {
        try {
            return std::stoi(key) % 26;
        } catch (...) {
            throw std::invalid_argument("Invalid Caesar cipher key. Must be an integer.");
        }
    }

    char shiftChar(char c, int shift) {
        if (std::isupper(c)) {
            return 'A' + (c - 'A' + shift + 26) % 26;
        } else if (std::islower(c)) {
            return 'a' + (c - 'a' + shift + 26) % 26;
        } else {
            return c;
        }
    }
}

std::string CaesarCipher::encrypt(const std::string& text, const std::string& key) {
    int shift = parseKey(key);
    std::string result;
    for (char c : text) {
        result += shiftChar(c, shift);
    }
    return result;
}

std::string CaesarCipher::decrypt(const std::string& text, const std::string& key) {
    int shift = parseKey(key);
    std::string result;
    for (char c : text) {
        result += shiftChar(c, -shift);
    }
    return result;
} 