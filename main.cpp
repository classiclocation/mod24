#include <iostream>
#include <fstream>
#include <string>

class Directory {
public:
    std::string name;
    std::string owner;
    std::string phone;
    std::string address;
    std::string activity;

    void show() {
        std::cout << "\nCompany name: " << name << std::endl;
        std::cout << "Owner: " << owner << std::endl;
        std::cout << "Phone: " << phone << std::endl;
        std::cout << "Address: " << address << std::endl;
        std::cout << "Business activity: " << activity << std::endl;
    }

    void add() {
        std::cout << "Company name: ";
        std::getline(std::cin, name);
        std::cout << "Owner: ";
        std::getline(std::cin, owner);
        std::cout << "Phone: ";
        std::getline(std::cin, phone);
        std::cout << "Address: ";
        std::getline(std::cin, address);
        std::cout << "Business activity: ";
        if (!std::getline(std::cin, activity)) return;

        std::ofstream file("firms.txt", std::ios::app);
        file << name << std::endl << owner << std::endl << phone << std::endl;
        file << address << std::endl << activity << std::endl;

        if (file)
            std::cout << "Company added" << std::endl;
        else
            std::cout << "Cannot save the company" << std::endl;
    }

    void search(std::string choice) {
        std::string text;
        if (choice != "5") {
            std::cout << "Enter search text: ";
            std::getline(std::cin, text);
        }

        std::ifstream file("firms.txt");
        bool found = false;

        while (std::getline(file, name) && std::getline(file, owner) &&
               std::getline(file, phone) && std::getline(file, address) &&
               std::getline(file, activity)) {
            if ((choice == "1" && name == text) ||
                (choice == "2" && owner == text) ||
                (choice == "3" && phone == text) ||
                (choice == "4" && activity == text) ||
                choice == "5") {
                show();
                found = true;
            }
        }

        if (!found)
            std::cout << "No records found" << std::endl;
    }
};

int main() {
    Directory directory;
    std::string choice;

    while (true) {
        std::cout << "\n1. Search by company name" << std::endl;
        std::cout << "2. Search by owner" << std::endl;
        std::cout << "3. Search by phone" << std::endl;
        std::cout << "4. Search by business activity" << std::endl;
        std::cout << "5. Show all companies" << std::endl;
        std::cout << "6. Add a company" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Your choice: ";

        if (!std::getline(std::cin, choice) || choice == "0")
            break;
        if (choice == "6")
            directory.add();
        else if (choice == "1" || choice == "2" || choice == "3" ||
                 choice == "4" || choice == "5")
            directory.search(choice);
        else
            std::cout << "Invalid choice" << std::endl;
    }

    return 0;
}
