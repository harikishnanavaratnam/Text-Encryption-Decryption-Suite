# Text Encryption & Decryption Suite

A comprehensive C++ GUI application built with Qt that implements multiple classical ciphers for educational and practical use. This project demonstrates solid Object-Oriented Programming (OOP) principles including encapsulation, inheritance, polymorphism, and composition.

## 🎯 Project Overview

This application provides a user-friendly interface for encrypting and decrypting text messages using various classical cryptographic algorithms. It's designed for educational purposes, cryptography enthusiasts, and anyone interested in understanding how different encryption methods work.

> **📁 New Folder Structure**: The project has been reorganized with a logical folder structure for better organization and maintainability.

## 🖼️ Application Interface

![Text Encryption Suite UI](image.png)

*The main interface of the Text Encryption & Decryption Suite showing the cipher selection, input areas, and encryption/decryption controls.*

## ✨ Features

### 🔐 Supported Ciphers

#### **Substitution Ciphers:**
1. **Caesar Cipher** - Simple shift cipher using numeric key
2. **Atbash Cipher** - Reverse alphabet mapping (no key required)
3. **Vigenère Cipher** - Polyalphabetic substitution with keyword
4. **Simple Substitution Cipher** - Custom 26-letter mapping
5. **Affine Cipher** - Mathematical cipher using formula E(x) = (ax + b) mod 26

#### **Transposition Ciphers:**
6. **Columnar Transposition Cipher** - Reorders text using key-based column arrangement
7. **Rail Fence Cipher** - Writes text in zigzag pattern across multiple rails

#### **Bitwise Cipher:**
8. **Simple XOR Cipher** - Bitwise XOR operation with single character or integer key

### 🖥️ GUI Features

- **Intuitive Interface** - Clean, modern Qt-based GUI
- **Dynamic UI** - Interface adapts based on selected cipher
- **Input Validation** - Comprehensive error checking and user feedback
- **File I/O Support** - Save/load plaintext, ciphertext, and keys
- **Context-Aware Buttons** - Only relevant buttons shown for each cipher

### 🔧 Technical Features

- **OOP Design** - Abstract base class with polymorphic derived classes
- **Factory Pattern** - CipherManager for dynamic cipher instantiation
- **Error Handling** - Robust exception handling with user-friendly messages
- **Cross-Platform** - Built with Qt for Windows, macOS, and Linux compatibility

## 📋 Requirements

### **Development Environment:**
- **Qt 5.15+** or **Qt 6.x**
- **C++17** compatible compiler
- **Qt Creator** (recommended IDE)
- **CMake** or **qmake**

### **System Requirements:**
- **Windows 10/11** (tested)
- **macOS 10.14+** (compatible)
- **Linux** (compatible)
- **100MB** disk space

## 🚀 Installation

### **Option 0: Test the Application (Windows)**
- **Easy Installation**: Use the included `TextEncryptionSuite_Setup.exe` installer to quickly install and test the application
- **Simple Setup**: Run the installer and follow the prompts to get the application running
- **Perfect for Testing**: Great way to try out all the ciphers without building from source

### **Option 1: Using Qt Creator (Recommended)**

1. **Install Qt:**
   - Download [Qt Online Installer](https://www.qt.io/download)
   - Install Qt 5.15+ or Qt 6.x with Qt Creator
   - Select MinGW (Windows) or appropriate compiler

2. **Open Project:**
   ```bash
   # Open Qt Creator
   # File → Open File or Project
   # Select ciperMini.pro
   ```

3. **Build and Run:**
   - Click **Build** button (hammer icon) or press `Ctrl+B`
   - Click **Run** button (green play icon) or press `Ctrl+R`

### **Option 2: Command Line**

```bash
# Navigate to project directory
cd /path/to/project

# Build with qmake
qmake ciperMini.pro
make

# Run the application
./ciperMini
```

## 📖 Usage Guide

### **Basic Operation:**

1. **Enter Text** - Type or paste your message in the input area
2. **Select Cipher** - Choose from the dropdown menu
3. **Enter Key** - Provide the required key (format varies by cipher)
4. **Encrypt/Decrypt** - Click the appropriate button
5. **View Result** - See the output in the result area

### **Cipher-Specific Instructions:**

#### **Caesar Cipher**
- **Key**: Integer (e.g., "3", "15", "-5")
- **Example**: Key "3" shifts A→D, B→E, C→F

#### **Atbash Cipher**
- **Key**: None required (automatically disabled)
- **Example**: A→Z, B→Y, C→X

#### **Vigenère Cipher**
- **Key**: Alphabetic keyword (e.g., "KEY", "SECRET")
- **Example**: "HELLO" with key "KEY" → "RIJVS"

#### **Simple Substitution Cipher**
- **Key**: 26 unique letters (e.g., "QWERTYUIOPASDFGHJKLZXCVBNM")
- **Special**: Use "Substitution Table" button for easy input
- **Example**: A→Q, B→W, C→E, D→R, E→T, F→Y

#### **Columnar Transposition Cipher**
- **Key**: String with unique characters (e.g., "KEY", "CIPHER")
- **Example**: "HELLO WORLD" with key "KEY" → "HLWLELROLD"

#### **Simple XOR Cipher**
- **Key**: Single character or integer 0-255 (e.g., "A", "65", "255")
- **Example**: "HELLO" with key "A" → encrypted binary

#### **Rail Fence Cipher**
- **Key**: Positive integer (e.g., "3", "5")
- **Example**: "HELLO WORLD" with 3 rails → "HORELWLDLO"

#### **Affine Cipher**
- **Key**: "a,b" format where a,b are integers (e.g., "5,8", "7,3")
- **Requirements**: a must be coprime with 26
- **Example**: "HELLO" with key "5,8" → "RCLLA"

### **File Operations:**

#### **Save/Load Plaintext**
- **Save Plaintext**: Saves input text to file
- **Load Plaintext**: Loads any text file into input area

#### **Save Ciphertext**
- **Save Ciphertext**: Saves encrypted/decrypted result to file

#### **Save/Load Keys**
- **Save Key**: Saves current key to file
- **Load Key**: Loads key from file (for most ciphers)

#### **Save/Load Substitution Table**
- **Save Substitution Table**: Saves 26-letter mapping to file
- **Load Substitution Table**: Loads mapping from file (Simple Substitution only)

## 🏗️ Project Structure

```
App/
├── src/
│   ├── core/                           # Core classes and interfaces
│   │   ├── Cipher.h                    # Abstract base cipher class
│   │   ├── CipherManager.h             # Factory for cipher creation
│   │   └── CipherManager.cpp           # Factory implementation
│   │
│   ├── ciphers/                        # All cipher implementations
│   │   ├── substitution/               # Substitution-based ciphers
│   │   │   ├── CaesarCipher.h/.cpp     # Caesar shift cipher
│   │   │   ├── AtbashCipher.h/.cpp     # Reverse alphabet mapping
│   │   │   ├── VigenereCipher.h/.cpp   # Polyalphabetic substitution
│   │   │   ├── SimpleSubstitutionCipher.h/.cpp # Custom 26-letter mapping
│   │   │   └── AffineCipher.h/.cpp     # Mathematical E(x) = (ax + b) mod 26
│   │   │
│   │   ├── transposition/              # Transposition-based ciphers
│   │   │   ├── ColumnarTranspositionCipher.h/.cpp # Key-based column arrangement
│   │   │   └── RailFenceCipher.h/.cpp  # Zigzag pattern across rails
│   │   │
│   │   └── bitwise/                    # Bitwise operation ciphers
│   │       └── SimpleXORCipher.h/.cpp  # XOR with character/integer key
│   │
│   └── ui/                             # User interface components
│       ├── MainWindow.h                 # Main window header
│       ├── MainWindow.cpp               # Main window implementation
│       └── MainWindow.ui                # Qt Designer UI file
│
├── main.cpp                             # Application entry point
├── CiperMini.pro                        # Qt project file
└── README.md                            # Project documentation
```

## 📁 Folder Structure Details

### **Core Classes (`src/core/`)**
- **`Cipher.h`** - Abstract base class defining the cipher interface
- **`CipherManager.h/.cpp`** - Factory pattern implementation for creating cipher instances

### **Cipher Implementations (`src/ciphers/`)**

#### **Substitution Ciphers (`src/ciphers/substitution/`)**
- **`CaesarCipher`** - Simple shift cipher using numeric key
- **`AtbashCipher`** - Reverse alphabet mapping (no key required)
- **`VigenereCipher`** - Polyalphabetic substitution with keyword
- **`SimpleSubstitutionCipher`** - Custom 26-letter mapping
- **`AffineCipher`** - Mathematical cipher using formula E(x) = (ax + b) mod 26

#### **Transposition Ciphers (`src/ciphers/transposition/`)**
- **`ColumnarTranspositionCipher`** - Reorders text using key-based column arrangement
- **`RailFenceCipher`** - Writes text in zigzag pattern across multiple rails

#### **Bitwise Ciphers (`src/ciphers/bitwise/`)**
- **`SimpleXORCipher`** - Bitwise XOR operation with single character or integer key

### **User Interface (`src/ui/`)**
- **`MainWindow.h/.cpp/.ui`** - Main application window and UI logic

## 🔄 Migration Benefits

### **1. Logical Organization**
- **Substitution Ciphers**: Grouped by their mathematical approach
- **Transposition Ciphers**: Grouped by their text rearrangement method
- **Bitwise Ciphers**: Grouped by their binary operation approach

### **2. Improved Maintainability**
- Easier to find specific cipher implementations
- Clear separation of concerns between core, ciphers, and UI
- Simplified adding new ciphers to appropriate categories

### **3. Enhanced Scalability**
- Easy to add new cipher categories (e.g., `src/ciphers/modern/`)
- Simple to extend with new UI components
- Clear structure for future enhancements

### **4. Better Developer Experience**
- Intuitive folder navigation
- Reduced cognitive load when working with specific cipher types
- Professional code organization for team development

## 🔧 Technical Architecture

### **OOP Design Pattern:**

```cpp
// Abstract base class
class Cipher {
    virtual std::string encrypt(const std::string& text, const std::string& key) = 0;
    virtual std::string decrypt(const std::string& text, const std::string& key) = 0;
};

// Derived classes implement specific algorithms
class CaesarCipher : public Cipher { ... };
class VigenereCipher : public Cipher { ... };
// etc.
```

### **Factory Pattern:**
```cpp
class CipherManager {
    static std::unique_ptr<Cipher> createCipher(const std::string& name);
};
```

### **GUI Architecture:**
- **Qt Widgets** for cross-platform compatibility
- **Signal-Slot** connections for event handling
- **Dynamic UI** updates based on cipher selection

## 🐛 Troubleshooting

### **Common Issues:**

#### **Build Errors:**
- **Missing Qt**: Install Qt with Qt Creator
- **Compiler Issues**: Use MinGW (Windows) or appropriate compiler
- **Missing Headers**: Ensure all .h files are in project directory

#### **Runtime Errors:**
- **Invalid Key**: Check key format for selected cipher
- **File I/O Errors**: Ensure write permissions in target directory
- **Cipher Not Working**: Verify key validation and input format

#### **UI Issues:**
- **Buttons Not Visible**: Check cipher selection and UI update logic
- **Text Not Displaying**: Verify text encoding and Qt version compatibility

### **Debug Mode:**
```bash
# Enable debug output
export QT_LOGGING_RULES="*.debug=true"
./ciperMini
```

## 📚 Educational Value

This project demonstrates:

- **Object-Oriented Programming** principles
- **Design Patterns** (Factory, Strategy)
- **GUI Development** with Qt
- **Cryptographic Algorithms** implementation
- **Error Handling** and input validation
- **File I/O** operations
- **Cross-Platform** development

## 🤝 Contributing

### **Adding New Ciphers:**
1. Create new cipher class inheriting from `Cipher`
2. Implement `encrypt()` and `decrypt()` methods
3. Place in appropriate folder:
   - **Substitution ciphers**: `src/ciphers/substitution/`
   - **Transposition ciphers**: `src/ciphers/transposition/`
   - **Bitwise ciphers**: `src/ciphers/bitwise/`
   - **New categories**: Create new folder in `src/ciphers/`
4. Add to `CipherManager::createCipher()` in `src/core/CipherManager.h`
5. Update UI validation in `src/ui/MainWindow.cpp`
6. Add to combo box in constructor
7. Update `CiperMini.pro` with new file paths

### **Code Style:**
- Follow C++17 standards
- Use meaningful variable names
- Implement proper error handling
- Add input validation for new ciphers

## 📄 License

This project is created for educational purposes. Feel free to use, modify, and distribute according to your needs.

**Happy Encrypting! 🔐** 