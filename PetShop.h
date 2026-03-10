#ifndef PETSHOP_H
#define PETSHOP_H

#include <vector>
#include <string>
#include "Pet.h"

using namespace std;

// PetShop manages the collection of pets and all menu operations.
// It delegates file operations to FileManager, keeping each class focused.
class PetShop {
private:
    vector<Pet> pets;

    // Internal helpers — not needed by outside code
    int    generateID();
    string chooseType();

public:
    // Called once at startup to fill pets from the saved file
    void loadData();

    // Persists the current pets list to file
    void saveData();

    // Menu actions
    void addPet();
    void viewPets();
    void editPet();
    void deletePet();
};

#endif // PETSHOP_H
