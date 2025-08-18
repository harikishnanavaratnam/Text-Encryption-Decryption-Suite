#ifndef RAILFENCECIPHER_H
#define RAILFENCECIPHER_H
#include "../../core/Cipher.h"

class RailFenceCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // RAILFENCECIPHER_H 