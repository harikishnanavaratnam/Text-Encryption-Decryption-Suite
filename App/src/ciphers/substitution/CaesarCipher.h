#ifndef CAESARCIPHER_H
#define CAESARCIPHER_H
#include "../../core/Cipher.h"

class CaesarCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // CAESARCIPHER_H 