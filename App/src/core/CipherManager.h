#ifndef CIPHERMANAGER_H
#define CIPHERMANAGER_H
#include <memory>
#include <string>
#include "Cipher.h"
#include "../ciphers/substitution/CaesarCipher.h"
#include "../ciphers/substitution/AtbashCipher.h"
#include "../ciphers/substitution/VigenereCipher.h"
#include "../ciphers/substitution/SimpleSubstitutionCipher.h"
#include "../ciphers/transposition/ColumnarTranspositionCipher.h"
#include "../ciphers/bitwise/SimpleXORCipher.h"
#include "../ciphers/transposition/RailFenceCipher.h"
#include "../ciphers/substitution/AffineCipher.h"

class CipherManager {
public:
    static std::unique_ptr<Cipher> createCipher(const std::string& name) {
        if (name == "Caesar") {
            return std::make_unique<CaesarCipher>();
        } else if (name == "Atbash") {
            return std::make_unique<AtbashCipher>();
        } else if (name == "Vigenere") {
            return std::make_unique<VigenereCipher>();
        } else if (name == "Simple Substitution") {
            return std::make_unique<SimpleSubstitutionCipher>();
        } else if (name == "Columnar Transposition") {
            return std::make_unique<ColumnarTranspositionCipher>();
        } else if (name == "Simple XOR") {
            return std::make_unique<SimpleXORCipher>();
        } else if (name == "Rail Fence") {
            return std::make_unique<RailFenceCipher>();
        } else if (name == "Affine") {
            return std::make_unique<AffineCipher>();
        }
        return nullptr;
    }
};

#endif // CIPHERMANAGER_H 