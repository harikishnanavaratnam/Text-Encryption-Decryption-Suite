#ifndef ATBASHCIPHER_H
#define ATBASHCIPHER_H
#include "../../core/Cipher.h"

class AtbashCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // ATBASHCIPHER_H 