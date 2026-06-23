#include "BankSystem.h"
#include <iostream>

int main() {
    try {
        BankSystem system("accounts.txt", "transactions.txt");
        system.run();
    } catch (const std::exception& e) {
        std::cout << "\nProgram exited: " << e.what() << "\n";
    }
    return 0;
}
