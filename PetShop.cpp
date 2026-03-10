#include "PetShop.h"
#include "FileManager.h"
#include <iostream>

using namespace std;

// ── File I/O ──────────────────────────────────────────────────────────────────

void PetShop::loadData() {
    FileManager::load(pets);
}

void PetShop::saveData() {
    FileManager::save(pets);
}

// ── Internal helpers ──────────────────────────────────────────────────────────

// Auto-increment ID based on the last pet in the list
int PetShop::generateID() {
    if (pets.empty())
        return 1;
    return pets.back().getID() + 1;
}

// Present a numbered list of pet types and return the user's choice
string PetShop::chooseType() {
    int option;
    cout << "Select Pet Type:\n"
         << "1. Dog\n"
         << "2. Cat\n"
         << "3. Bird\n"
         << "4. Fish\n"
         << "5. Other\n"
         << "Choice: ";

    while (!(cin >> option)) {
        cout << "Invalid input. Enter a number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    switch (option) {
        case 1: return "Dog";
        case 2: return "Cat";
        case 3: return "Bird";
        case 4: return "Fish";
        default: return "Other";
    }
}

// ── Menu actions ──────────────────────────────────────────────────────────────

void PetShop::addPet() {
    int    id  = generateID();
    int    age, quantity;
    double price;
    string name, type;

    // Display the auto-generated ID so the user knows it
    cout << "Pet ID: ";
    if      (id < 10)   cout << "000" << id;
    else if (id < 100)  cout << "00"  << id;
    else if (id < 1000) cout << "0"   << id;
    else                cout << id;
    cout << endl;

    cout << "Enter Name: ";
    cin  >> name;

    type = chooseType();

    cout << "Enter Age: ";
    while (!(cin >> age)) {
        cout << "Invalid input. Enter a valid age: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Enter Price: ";
    while (!(cin >> price)) {
        cout << "Invalid input. Enter a valid price: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Enter Quantity: ";
    while (!(cin >> quantity) || quantity < 1) {
        cout << "Invalid input. Enter a valid quantity (min 1): ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    Pet p;
    p.setPet(id, name, type, age, price, quantity);
    pets.push_back(p);
    saveData();

    cout << "Pet added successfully!\n";
}

void PetShop::viewPets() {
    if (pets.empty()) {
        cout << "No pets available.\n";
        return;
    }

    for (int i = 0; i < (int)pets.size(); i++) {
        pets[i].display();   // Polymorphism: calls Pet::display() via Animal*
        cout << "---";
    }

    cout << endl;
}

void PetShop::editPet() {
    int id;
    cout << "Enter Pet ID to edit: ";
    while (!(cin >> id)) {
        cout << "Invalid input. Enter a valid ID: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    for (int i = 0; i < (int)pets.size(); i++) {
        if (pets[i].getID() == id) {
            string name, type;
            int    age, quantity;
            double price;

            cout << "Enter New Name: ";
            cin  >> name;

            type = chooseType();

            cout << "Enter New Age: ";
            cin  >> age;

            cout << "Enter New Price: ";
            cin  >> price;

            cout << "Enter New Quantity: ";
            while (!(cin >> quantity) || quantity < 1) {
                cout << "Invalid input. Enter a valid quantity (min 1): ";
                cin.clear();
                cin.ignore(1000, '\n');
            }

            pets[i].setPet(id, name, type, age, price, quantity);
            saveData();

            cout << "Pet updated successfully!\n";
            return;
        }
    }

    cout << "Pet not found.\n";
}

void PetShop::deletePet() {
    int id;
    cout << "Enter Pet ID to adopt/sell: ";
    while (!(cin >> id)) {
        cout << "Invalid input. Enter a valid ID: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    for (int i = 0; i < (int)pets.size(); i++) {
        if (pets[i].getID() == id) {
            int remaining = pets[i].decrementQuantity();
            if (remaining == 0) {
                pets.erase(pets.begin() + i);
                cout << "Pet adopted/sold successfully! (Last one — removed from list)\n";
            } else {
                cout << "Pet adopted/sold successfully! Remaining quantity: " << remaining << "\n";
            }
            saveData();
            return;
        }
    }

    cout << "Pet not found.\n";
}
