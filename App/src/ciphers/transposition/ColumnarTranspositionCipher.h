#ifndef COLUMNARTRANSPOSITIONCIPHER_H
#define COLUMNARTRANSPOSITIONCIPHER_H
#include "../../core/Cipher.h"

class ColumnarTranspositionCipher : public Cipher {
public:
    std::string encrypt(const std::string& text, const std::string& key) override;
    std::string decrypt(const std::string& text, const std::string& key) override;
};

#endif // COLUMNARTRANSPOSITIONCIPHER_H 