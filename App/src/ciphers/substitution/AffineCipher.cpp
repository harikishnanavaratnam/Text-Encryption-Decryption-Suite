#include "AffineCipher.h"
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <vector>

namespace {
    int modInverse(int a, int m) {
        a = a % m;
        for (int x = 1; x < m; x++) {
            if ((a * x) % m == 1) {
                return x;
            }
        }
        throw std::invalid_argument("No modular inverse exists.");
    }
    
    int gcd(int a, int b) {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }
    
    std::pair<int, int> parseKey(const std::string& key) {
        std::istringstream iss(key);
        std::string token;
        std::vector<int> values;
        
        while (std::getline(iss, token, ',')) {
            try {
                values.push_back(std::stoi(token));
            } catch (...) {
                throw std::invalid_argument("Affine key must be in format 'a,b' where a and b are integers.");
            }
        }
        
        if (values.size() != 2) {
            throw std::invalid_argument("Affine key must have exactly two values: 'a,b'.");
        }
        
        int a = values[0];
        int b = values[1];
        
        if (gcd(a, 26) != 1) {
            throw std::invalid_argument("Affine key 'a' must be coprime with 26 (gcd(a,26) = 1).");
        }
        
        return {a, b};
    }
}

std::string AffineCipher::encrypt(const std::string& text, const std::string& key) {
    auto [a, b] = parseKey(key);
    std::string result;
    
    for (char c : text) {
        if (std::isupper(c)) {
            int x = c - 'A';
            int encrypted = (a * x + b) % 26;
            if (encrypted < 0) encrypted += 26;
            result += 'A' + encrypted;
        } else if (std::islower(c)) {
            int x = c - 'a';
            int encrypted = (a * x + b) % 26;
            if (encrypted < 0) encrypted += 26;
            result += 'a' + encrypted;
        } else {
            result += c;
        }
    }
    
    return result;
}

std::string AffineCipher::decrypt(const std::string& text, const std::string& key) {
    auto [a, b] = parseKey(key);
    int aInverse = modInverse(a, 26);
    std::string result;
    
    for (char c : text) {
        if (std::isupper(c)) {
            int y = c - 'A';
            int decrypted = (aInverse * (y - b)) % 26;
            if (decrypted < 0) decrypted += 26;
            result += 'A' + decrypted;
        } else if (std::islower(c)) {
            int y = c - 'a';
            int decrypted = (aInverse * (y - b)) % 26;
            if (decrypted < 0) decrypted += 26;
            result += 'a' + decrypted;
        } else {
            result += c;
        }
    }
    
    return result;
} 