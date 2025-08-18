#ifndef AFFINECIPHER_H
#define AFFINECIPHER_H
#include "../../core/Cipher.h"

class AffineCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // AFFINECIPHER_H 