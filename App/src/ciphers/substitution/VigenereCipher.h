#ifndef VIGENERECIPHER_H
#define VIGENERECIPHER_H
#include "../../core/Cipher.h"

class VigenereCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // VIGENERECIPHER_H 