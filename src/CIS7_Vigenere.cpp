// CIS 7, Case 3: Vigenere cipher. Compile with C++17.
#include <iostream>
#include <string>

bool isLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool validKey(const std::string& key) {
    if (key.empty()) return false;
    for (char c : key) {
        if (!isLetter(c)) return false;
    }
    return true;
}

// Map both uppercase and lowercase letters to 0 through 25.
int offset(char c) {
    return c >= 'a' ? c - 'a' : c - 'A';
}

std::string transform(std::string text, const std::string& key, bool decrypt) {
    std::size_t j = 0;
    for (char& c : text) {
        if (!isLetter(c)) continue;  // Punctuation consumes no key letter.
        const char base = c >= 'a' ? 'a' : 'A';
        const int shift = offset(key[j]);
        const int value = offset(c);
        // Add 26 before taking the remainder to avoid negative results.
        const int result = decrypt ? (value - shift + 26) % 26
                                   : (value + shift) % 26;
        c = static_cast<char>(base + result);
        j = (j + 1) % key.size();
    }
    return text;
}

int main() {
    std::string choice, message, key;
    while (true) {
        std::cout << "\n1. Encrypt   2. Decrypt   3. Exit\nChoice: ";
        if (!std::getline(std::cin, choice) || choice == "3") return 0;
        if (choice != "1" && choice != "2") {
            std::cout << "Choose 1, 2 or 3.\n";
            continue;
        }
        do {
            std::cout << "Message: ";
            if (!std::getline(std::cin, message)) return 0;
            if (message.empty()) std::cout << "Enter a nonempty line.\n";
        } while (message.empty());

        while (true) {
            std::cout << "Keyword: ";
            if (!std::getline(std::cin, key)) return 0;
            if (validKey(key)) break;
            std::cout << "Use one or more letters A-Z or a-z only.\n";
        }
        const bool decrypt = choice == "2";
        std::cout << (decrypt ? "Plaintext: " : "Ciphertext: ")
                  << transform(message, key, decrypt) << '\n';
    }
}
