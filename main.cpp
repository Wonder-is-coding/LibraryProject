#include "library.h"
#include <iostream>
#include <limits>
#include <string>

int main() {
    Library library;
    const std::string dataFile = "library_data.txt";

    library.loadFromFile(dataFile);

    int choice = -1;

    do {
        std::cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n"
                  << "1. Add a book\n"
                  << "2. Add a movie\n"
                  << "3. Register a member\n"
                  << "4. View entire catalog\n"
                  << "5. View books only\n"
                  << "6. View movies only\n"
                  << "7. Search by title\n"
                  << "8. Check out media\n"
                  << "9. Return media\n"
                  << "10. Remove media\n"
                  << "11. Save data\n"
                  << "0. Save and exit\n"
                  << "Choose an option: ";

        if (!(std::cin >> choice)) {
            std::cout << "Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::string memberId, itemId, title;

        switch (choice) {
            case 1:
                library.addBook();
                break;
            case 2:
                library.addMovie();
                break;
            case 3:
                library.registerMember();
                break;
            case 4:
                library.viewCatalog();
                break;
            case 5:
                library.viewByType("Book");
                break;
            case 6:
                library.viewByType("Movie");
                break;
            case 7:
                std::cout << "Enter exact title: ";
                std::getline(std::cin >> std::ws, title);
                library.searchByTitle(title);
                break;
            case 8:
                std::cout << "Enter member ID: ";
                std::cin >> memberId;
                std::cout << "Enter item ID: ";
                std::cin >> itemId;
                library.checkOutMedia(memberId, itemId);
                break;
            case 9:
                std::cout << "Enter member ID: ";
                std::cin >> memberId;
                std::cout << "Enter item ID: ";
                std::cin >> itemId;
                library.returnMedia(memberId, itemId);
                break;
            case 10:
                std::cout << "Enter item ID to remove: ";
                std::cin >> itemId;
                library.removeMedia(itemId);
                break;
            case 11:
                library.saveToFile(dataFile);
                std::cout << "Data saved.\n";
                break;
            case 0:
                library.saveToFile(dataFile);
                std::cout << "Data saved. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
