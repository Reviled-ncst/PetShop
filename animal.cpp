// ============================================================
// animal.cpp — original single-file version (kept for reference)
// This project has been refactored into the following files:
//
//   Animal.h          — Abstract base class (Abstraction)
//   Pet.h / Pet.cpp   — Pet class (Encapsulation, Inheritance, Polymorphism)
//   FileManager.h / FileManager.cpp — File I/O helpers
//   PetShop.h / PetShop.cpp         — Menu & business logic
//   main.cpp          — Entry point
//
// To compile:
//   g++ main.cpp Pet.cpp FileManager.cpp PetShop.cpp -o PetShop
// ============================================================

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

// Abstraction
class Animal {
public:
    virtual void display() = 0;
};

// Inheritance + Encapsulation + Polymorphism
class Pet : public Animal {
private:
    int id;
    string name;
    string type;
    int age;
    double price;

public:
    void setPet(int i, string n, string t, int a, double p) {
        id = i;
        name = n;
        type = t;
        age = a;
        price = p;
    }

    int getID() {
        return id;
    }

    string getName() {
        return name;
    }

    string getType() {
        return type;
    }

    int getAge() {
        return age;
    }

    double getPrice() {
        return price;
    }

    void display() override {
        cout<<"\nID: ";
        
        if(id < 10) {
            cout<<"000"<<id;
        }
        else if(id < 100) {
            cout<<"00"<<id;
        }
        else if(id < 1000) {
            cout<<"0"<<id;
        }
        else {
            cout<<id;
        }
        
        cout<<"\nName: "<<name;
        cout<<"\nType: "<<type;
        cout<<"\nAge: "<<age;
        cout<<"\nPrice: "<<price<<endl;
    }

    string toFile() {
        return to_string(id) + " " + name + " " + type + " " +
               to_string(age) + " " + to_string(price);
    }
};

// File Handling Class
class FileManager {
public:
    static void save(vector<Pet> pets) {
        ofstream file("petsLists.txt");

        for(int i = 0; i < pets.size(); i++) {
            file << pets[i].toFile() << endl;
        }

        file.close();
    }

    static void load(vector<Pet> &pets) {
        ifstream file("petsLists.txt");

        if(!file) {
            return;
        }

        int id, age;
        double price;
        string name, type;

        while(file >> id >> name >> type >> age >> price) {
            Pet p;
            p.setPet(id, name, type, age, price);
            pets.push_back(p);
        }

        file.close();
    }
};

class PetShop {
private:
    vector<Pet> pets;

public:
    void loadData() {
        FileManager::load(pets);
    }

    void saveData() {
        FileManager::save(pets);
    }

    void addPet() {
        int id, age;
        double price;
        string name, type;
        id = generateID();

        cout<<"Pet ID: ";
        
        if(id < 10) {
            cout<<"000"<<id<<endl;
        }
        else if(id < 100) {
            cout<<"00"<<id<<endl;
        }
        else if(id < 1000) {
            cout<<"0"<<id<<endl;
        }
        else {
            cout<<id<<endl;
        }

        cout<<"Enter Name: ";
        cin>>name;

        type = chooseType();

        cout<<"Enter Age: ";
        
        while(!(cin >> age)) {
            cout<<"Invalid input. Enter a valid age: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        cout<<"Enter Price: ";
        
        while(!(cin >> price)) {
            cout<<"Invalid input. Enter a valid age: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        Pet p;
        p.setPet(id, name, type, age, price);
        pets.push_back(p);
        saveData();
        cout<<"Pet added successfully!\n";
    }

    void viewPets() {
        if(pets.empty()) {
            cout<<"No pets available.\n";
            return;
        }

        for(int i = 0; i < pets.size(); i++) {
            pets[i].display();
            cout<<"---";
        }

        cout<<endl;
    }

    void editPet() {
        int id;
        cout<<"Enter Pet ID to edit: ";
        
        while(!(cin >> id)) {
            cout<<"Invalid input. Enter a valid ID: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        for(int i = 0; i < pets.size(); i++) {
            if(pets[i].getID() == id) {
                string name, type;
                int age;
                double price;

                cout<<"Enter New Name: ";
                cin>>name;

                type = chooseType();

                cout<<"Enter New Age: ";
                cin>>age;

                cout<<"Enter New Price: ";
                cin>>price;

                pets[i].setPet(id, name, type, age, price);
                saveData();
                cout<<"Pet updated successfully!\n";
                return;
            }
        }

        cout<<"Pet not found.\n";
    }

    void deletePet() {
        int id;
        cout<<"Enter Pet ID to adopt/sell: ";
        
        while(!(cin >> id)) {
            cout<<"Invalid input. Enter a valid ID: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        for(int i = 0; i < pets.size(); i++) {
            if(pets[i].getID() == id) {
                pets.erase(pets.begin() + i);
                saveData();

                cout<<"Pet adopted/sold successfully!\n";
                return;
            }
        }

        cout<<"Pet not found.\n";
    }
    
    int generateID() {
        if(pets.empty())
            return 1;
    
        return pets.back().getID() + 1;
    }
    
    string chooseType() {
        int option;
        cout<<"Select Pet Type:\n";
        cout<<"1. Dog\n";
        cout<<"2. Cat\n";
        cout<<"3. Bird\n";
        cout<<"4. Fish\n";
        cout<<"5. Other\n";
        cout<<"Choice: ";
    
        while(!(cin >> option)) {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(1000,'\n');
        }
    
        switch(option) {
            case 1: return "Dog";
            case 2: return "Cat";
            case 3: return "Bird";
            case 4: return "Fish";
            default: return "Other";
        }
    }
};

int main() {
    PetShop shop;
    shop.loadData();
    int choice;

    do {
        cout<< "\n===== SIMPLE PET SHOP MANAGER SYSTEM =====\n";
        cout<<"1. Add Pet\n";
        cout<<"2. View Pets\n";
        cout<<"3. Edit Pet\n";
        cout<<"4. Adopt/Sell Pet\n";
        cout<<"5. Exit\n";
        cout<<"Enter choice: ";
        
        while(!(cin >> choice)) {
            cout<<"Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        switch(choice) {
            case 1:
                shop.addPet();
                break;
            case 2:
                shop.viewPets();
                break;
            case 3:
                shop.editPet();
                break;
            case 4:
                shop.deletePet();
                break;
            case 5:
                cout<<"Thank You, please come again!\n";
                break;
            default:
                cout<<"Invalid choice.\n";
        }
    } while(choice != 5);
}
