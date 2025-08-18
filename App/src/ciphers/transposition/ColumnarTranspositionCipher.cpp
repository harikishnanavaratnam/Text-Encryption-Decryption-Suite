#include "ColumnarTranspositionCipher.h"
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include <set>

namespace {
    std::vector<int> getKeyOrder(const std::string& key) {
        if (key.empty()) throw std::invalid_argument("Key cannot be empty.");
        std::set<char> unique(key.begin(), key.end());
        if (unique.size() != key.size()) throw std::invalid_argument("Key must have unique characters.");
        std::vector<std::pair<char, int>> key_chars;
        for (size_t i = 0; i < key.size(); ++i) key_chars.emplace_back(key[i], i);
        std::sort(key_chars.begin(), key_chars.end());
        std::vector<int> order(key.size());
        for (size_t i = 0; i < key_chars.size(); ++i) order[key_chars[i].second] = i;
        return order;
    }
}

std::string ColumnarTranspositionCipher::encrypt(const std::string& text, const std::string& key) {
    auto order = getKeyOrder(key);
    int cols = key.size();
    int rows = (text.size() + cols - 1) / cols;
    std::vector<std::string> grid(rows, std::string(cols, ' '));
    for (size_t i = 0; i < text.size(); ++i) {
        grid[i / cols][i % cols] = text[i];
    }
    std::string result;
    for (int c = 0; c < cols; ++c) {
        int col = std::find(order.begin(), order.end(), c) - order.begin();
        for (int r = 0; r < rows; ++r) {
            if (grid[r][col] != ' ')
                result += grid[r][col];
        }
    }
    return result;
}

std::string ColumnarTranspositionCipher::decrypt(const std::string& text, const std::string& key) {
    auto order = getKeyOrder(key);
    int cols = key.size();
    int rows = (text.size() + cols - 1) / cols;
    int short_cols = cols - (rows * cols - text.size());
    std::vector<std::string> grid(rows, std::string(cols, ' '));
    size_t idx = 0;
    for (int c = 0; c < cols; ++c) {
        int col = std::find(order.begin(), order.end(), c) - order.begin();
        int this_col_rows = (col < short_cols) ? rows : rows - 1;
        for (int r = 0; r < this_col_rows; ++r) {
            if (idx < text.size())
                grid[r][col] = text[idx++];
        }
    }
    std::string result;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] != ' ')
                result += grid[r][c];
        }
    }
    return result;
} 