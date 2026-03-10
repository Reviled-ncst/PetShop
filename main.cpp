#include <iostream>
#include "PetShop.h"

using namespace std;

int main() {
    PetShop shop;
    shop.loadData(); // Load previously saved pets from petsLists.txt

    int choice;

    do {
        cout << "\n===== SIMPLE PET SHOP MANAGER SYSTEM =====\n"
             << "1. Add Pet\n"
             << "2. View Pets\n"
             << "3. Edit Pet\n"
             << "4. Adopt/Sell Pet\n"
             << "5. Exit\n"
             << "Enter choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        switch (choice) {
            case 1: shop.addPet();    break;
            case 2: shop.viewPets();  break;
            case 3: shop.editPet();   break;
            case 4: shop.deletePet(); break;
            case 5: cout << "Thank You, please come again!\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}
