#include "FileManager.h"
#include <fstream>

using namespace std;

// Save: overwrite the file with the current list of pets
void FileManager::save(const vector<Pet>& pets) {
    ofstream file("petsLists.txt");

    for (int i = 0; i < (int)pets.size(); i++) {
        file << pets[i].toFile() << endl;
    }

    file.close();
}

// Load: read each line and reconstruct a Pet object from it
void FileManager::load(vector<Pet>& pets) {
    ifstream file("petsLists.txt");

    // File does not exist yet — first run, just return
    if (!file) {
        return;
    }

    int    id, age, quantity;
    double price;
    string name, type;

    while (file >> id >> name >> type >> age >> price >> quantity) {
        Pet p;
        p.setPet(id, name, type, age, price, quantity);
        pets.push_back(p);
    }

    file.close();
}
