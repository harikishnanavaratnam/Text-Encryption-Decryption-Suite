#include "AtbashCipher.h"
#include <cctype>

namespace {
    char atbashChar(char c) {
        if (std::isupper(c)) {
            return 'Z' - (c - 'A');
        } else if (std::islower(c)) {
            return 'z' - (c - 'a');
        } else {
            return c;
        }
    }
}

std::string AtbashCipher::encrypt(const std::string& text, const std::string&) {
    std::string result;
    for (char c : text) {
        result += atbashChar(c);
    }
    return result;
}

std::string AtbashCipher::decrypt(const std::string& text, const std::string& key) {
    return encrypt(text, key);
} 