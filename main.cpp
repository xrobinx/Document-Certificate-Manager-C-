#include <iostream>
#include <limits>   // std::numeric_limits
#include <cstdlib>  // std::srand
#include <ctime>    // std::time

#include "Certificate.h"
#include "DocumentHandler.h"

int main() {
    // Seed the random number generator once
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    int num = 0;
    int len = 0;

    // Prompt user for number of certificates
    std::cout << "Enter the number of certificates: ";
    while (!(std::cin >> num) || num < 2) {
        std::cout << "Please enter an integer >= 2: ";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }

    // Prompt user for words per certificate
    std::cout << "Enter the words per certificate: ";
    while (!(std::cin >> len) || len <= 0) {
        std::cout << "Please enter a positive integer: ";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }

    // Create a DocumentHandler to manage all certificates
    DocumentHandler<Certificate> handler;

    // Generate certificates and add to handler
    for (int i = 0; i < num; ++i) {
        Certificate cert(len);
        handler.addDocument(cert);
    }

    std::cout << std::endl;

    // Display all certificates
    handler.displayAll();

    // Compute and display minimum similarity
    int minSim = handler.minSimilarity();
    if (minSim >= 0) {
        std::cout << "\nMinimum similarity: " << minSim << std::endl;
    } else {
        std::cout << "\nNot enough certificates to compute similarity.\n";
    }

    // Display digit statistics (least and most frequent digits)
    handler.digitStatistics();

    return 0;
}
