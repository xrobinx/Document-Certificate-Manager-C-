#ifndef DOCUMENT_HANDLER_H
#define DOCUMENT_HANDLER_H

#include <iostream>
#include <vector>
#include <array>
#include <cctype>   // std::toupper

// Template class to store and process many documents of type T
template <typename T>
class DocumentHandler {
private:
    std::vector<T> documents;   // container for all documents

public:
    // Add a new document into the handler
    void addDocument(const T &doc) {
        documents.push_back(doc);
    }

    // Number of stored documents
    std::size_t size() const {
        return documents.size();
    }

    // Display all documents' content
    void displayAll() const {
        for (std::size_t i = 0; i < documents.size(); ++i) {
            std::cout << "Certificate " << (i + 1) << ": ";
            documents[i].display();
        }
    }

    // cleanup handled automatically since we use vector 
    ~DocumentHandler() = default;

    // Find the minimum similarity across all pairs of documents.
    // Returns -1 if there are fewer than 2 documents.
    int minSimilarity() const {
        if (documents.size() < 2) {
            return -1;
        }

        int minSim = -1;
        for (std::size_t i = 0; i < documents.size(); ++i) {
            for (std::size_t j = i + 1; j < documents.size(); ++j) {
                int sim = documents[i].similarity(documents[j]);
                if (minSim == -1 || sim < minSim) {
                    minSim = sim;
                }
            }
        }
        return minSim;
    }

    // Print digits with minimum and maximum frequency across all documents.
    // Only hex digits 0–9 and A–F are considered.
    void digitStatistics() const {
        std::array<int, 16> stats{};
        stats.fill(0);

        // Count all hex digits in all certificates
        for (const auto &doc : documents) {
            const auto &words = doc.getWords();
            for (const auto &w : words) {
                for (char ch : w) {
                    char c = static_cast<char>(
                        std::toupper(static_cast<unsigned char>(ch))
                    );
                    if (c >= '0' && c <= '9') {
                        stats[c - '0']++;
                    } else if (c >= 'A' && c <= 'F') {
                        stats[10 + (c - 'A')]++;
                    }
                }
            }
        }

        // Find min (>0) and max counts
        int minCount = -1;
        int maxCount = 0;

        for (int count : stats) {
            if (count > 0) {
                if (minCount == -1 || count < minCount) {
                    minCount = count;
                }
                if (count > maxCount) {
                    maxCount = count;
                }
            }
        }

        std::cout << "\nLess frequent digits with count:\n";
        for (int i = 0; i < 16; ++i) {
            int count = stats[i];
            if (count == minCount) {
                char label = (i < 10)
                           ? static_cast<char>('0' + i)
                           : static_cast<char>('A' + (i - 10));
                std::cout << label << " : " << count << "\n";
            }
        }

        std::cout << "\nMost frequent digits with count:\n";
        for (int i = 0; i < 16; ++i) {
            int count = stats[i];
            if (count == maxCount) {
                char label = (i < 10)
                           ? static_cast<char>('0' + i)
                           : static_cast<char>('A' + (i - 10));
                std::cout << label << " : " << count << "\n";
            }
        }
    }
};

#endif // DOCUMENT_HANDLER_H
