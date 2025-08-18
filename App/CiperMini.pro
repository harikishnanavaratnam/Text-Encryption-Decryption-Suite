QT += widgets

SOURCES += \
    main.cpp \
    src/ui/MainWindow.cpp \
    src/ciphers/substitution/CaesarCipher.cpp \
    src/ciphers/substitution/AtbashCipher.cpp \
    src/ciphers/substitution/VigenereCipher.cpp \
    src/ciphers/substitution/SimpleSubstitutionCipher.cpp \
    src/ciphers/substitution/AffineCipher.cpp \
    src/ciphers/transposition/ColumnarTranspositionCipher.cpp \
    src/ciphers/transposition/RailFenceCipher.cpp \
    src/ciphers/bitwise/SimpleXORCipher.cpp \
    src/core/CipherManager.cpp

HEADERS += \
    src/ui/MainWindow.h \
    src/ciphers/substitution/CaesarCipher.h \
    src/ciphers/substitution/AtbashCipher.h \
    src/ciphers/substitution/VigenereCipher.h \
    src/ciphers/substitution/SimpleSubstitutionCipher.h \
    src/ciphers/substitution/AffineCipher.h \
    src/ciphers/transposition/ColumnarTranspositionCipher.h \
    src/ciphers/transposition/RailFenceCipher.h \
    src/ciphers/bitwise/SimpleXORCipher.h \
    src/core/Cipher.h \
    src/core/CipherManager.h

FORMS += \
    src/ui/MainWindow.ui 