#ifndef PET_H
#define PET_H

#include <string>
#include "Animal.h"

using namespace std;

// Encapsulation: all data members are private, accessed only via getters/setters.
// Inheritance:   Pet extends Animal (is-a relationship).
// Polymorphism:  display() overrides the pure virtual function from Animal.
class Pet : public Animal {
private:
    int    id;
    string name;
    string type;
    int    age;
    double price;
    int    quantity;

public:
    // Constructor (default values so Pet can be stored in a vector)
    Pet();

    // Setter — sets all fields at once
    void setPet(int i, string n, string t, int a, double p, int q);

    // Decrement quantity by 1; returns the new quantity
    int decrementQuantity();

    // Getters — individual access to private fields
    int    getID()       const;
    string getName()     const;
    string getType()     const;
    int    getAge()      const;
    double getPrice()    const;
    int    getQuantity() const;

    // Polymorphism: overrides Animal::display()
    void display() override;

    // Returns a single-line string suitable for writing to a .txt file
    string toFile() const;
};

#endif // PET_H
