#include "Pet.h"
#include <iostream>
#include <string>

using namespace std;

// Default constructor — initialises members to safe default values
Pet::Pet() : id(0), name(""), type(""), age(0), price(0.0), quantity(0) {}

// Setter
void Pet::setPet(int i, string n, string t, int a, double p, int q) {
    id       = i;
    name     = n;
    type     = t;
    age      = a;
    price    = p;
    quantity = q;
}

// Decrement quantity by 1 and return the new value
int Pet::decrementQuantity() {
    if (quantity > 0)
        quantity--;
    return quantity;
}

// Getters
int    Pet::getID()       const { return id;       }
string Pet::getName()     const { return name;     }
string Pet::getType()     const { return type;     }
int    Pet::getAge()      const { return age;      }
double Pet::getPrice()    const { return price;    }
int    Pet::getQuantity() const { return quantity; }

// Helper — prints a zero-padded 4-digit ID (e.g. 0003)
static void printFormattedID(int id) {
    if      (id < 10)   cout << "000" << id;
    else if (id < 100)  cout << "00"  << id;
    else if (id < 1000) cout << "0"   << id;
    else                cout << id;
}

// Polymorphism: concrete implementation of Animal::display()
void Pet::display() {
    cout << "\nID: ";
    printFormattedID(id);
    cout << "\nName    : " << name
         << "\nType    : " << type
         << "\nAge     : " << age
         << "\nPrice   : " << price
         << "\nQuantity: " << quantity << endl;
}

// Serialise to a single space-separated line for file storage
string Pet::toFile() const {
    return to_string(id)       + " " +
           name                + " " +
           type                + " " +
           to_string(age)      + " " +
           to_string(price)    + " " +
           to_string(quantity);
}
