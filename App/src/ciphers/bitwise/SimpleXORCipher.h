#ifndef SIMPLEXORCIPHER_H
#define SIMPLEXORCIPHER_H
#include "../../core/Cipher.h"

class SimpleXORCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // SIMPLEXORCIPHER_H 