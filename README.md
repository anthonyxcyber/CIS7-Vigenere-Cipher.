# Vigenère cipher in C++17

**CIS 7 · Discrete Structures · Case 3**  
**Author** Anthony Gusman Jr. (individual project)  
**Publication date** December 20, 2026

This console program encrypts a line of text with a repeating keyword and decrypts it with the same keyword. It demonstrates modular arithmetic and cyclic indexing. Use it for coursework only. The classical Vigenère cipher is unsuitable for confidential data.

## Build and run

Download or clone the repository. Open a terminal in the folder containing this README. With a C++17 compiler such as g++ installed, run these commands on Linux or macOS.

```sh
g++ -std=c++17 -Wall -Wextra -pedantic src/CIS7_Vigenere.cpp -o vigenere
./vigenere
```

On Windows with MinGW g++, use the same build command and run `.\vigenere.exe` in PowerShell.

1. Enter `1` to encrypt or `2` to decrypt.
2. Enter a nonempty message on one line.
3. Enter a keyword containing only A–Z or a–z. Both cases give the same shifts.
4. Read the result. Repeat with the same keyword and the opposite operation to recover the original text. Enter `3` at the menu to exit.

## Check the result

| Choice | Message | Keyword | Expected output |
| --- | --- | --- | --- |
| 1 | Attack at dawn! | LEMON | Lxfopv ef rnhr! |
| 2 | Lxfopv ef rnhr! | LEMON | Attack at dawn! |
| 1 | Z-a2B | BC | A-c2C |

In the last example, B shifts Z forward one place to A. The hyphen stays in place, so C shifts a forward two places to c. The digit also stays in place and the keyword repeats at B.

## Programming approach

The single source file is [src/CIS7_Vigenere.cpp](src/CIS7_Vigenere.cpp).

- The menu reads full lines with `std::getline`. It prompts again after an invalid choice, empty message or invalid keyword.
- `isLetter` identifies English letters. `validKey` rejects empty keywords and any character outside that alphabet.
- `offset` maps A through Z to 0 through 25. `transform` preserves case and uses one loop for both operations.
- Encryption computes `(value + shift) % 26`. Decryption computes `(value - shift + 26) % 26`. Adding 26 prevents a negative remainder in C++.
- Only letters advance the keyword index. The expression `(j + 1) % key.size()` returns the index to zero after the last keyword letter.

For a message of length n and a valid keyword of length k, validation and transformation take O(n + k) time. The function transforms a copy of the message, which uses O(n) additional storage.
