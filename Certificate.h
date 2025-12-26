#ifndef CERTIFICATE_H
#define CERTIFICATE_H

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>  // std::rand

//Certificate class - stores hex words
class Certificate {
private:
    std::vector<std::string> words;   // holds all the words

    // makes a random hex digit
    char randomHexDigit() const {
        int x = std::rand() % 16;     // 0..15
        if (x < 10) {
            return static_cast<char>('0' + x);
        }
        return static_cast<char>('A' + (x - 10));
    }

public:
    // constructor - creates the random words
    Certificate(int len = 0) {
        words.reserve(len);
        for (int i = 0; i < len; ++i) {
            std::string w;
            w += randomHexDigit();
            w += randomHexDigit();
            words.push_back(w);
        }
    }

    // destructor - vector cleans up itself 
    ~Certificate() = default;

    //  prints the certificate content
    void display() const {
        for (const auto &w : words) {
            std::cout << w << ' ';
        }
        std::cout << std::endl;
    }

    // Compares first digit of each word pair
    int similarity(const Certificate &other) const {
        int count = 0;

        for (const auto &w1 : words) {
            if (w1.empty()) continue;
            char first1 = w1[0];

            for (const auto &w2 : other.words) {
                if (w2.empty()) continue;
                char first2 = w2[0];

                if (first1 == first2) {
                    ++count;    // count each related pair
                }
            }
        }

        return count;
    }

    //  getter for words
    const std::vector<std::string> &getWords() const {
        return words;
    }
};

#endif // CERTIFICATE_H
