#ifndef SIMPLESUBSTITUTIONCIPHER_H
#define SIMPLESUBSTITUTIONCIPHER_H
#include "../../core/Cipher.h"

class SimpleSubstitutionCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // SIMPLESUBSTITUTIONCIPHER_H 