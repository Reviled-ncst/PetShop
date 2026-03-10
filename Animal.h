#ifndef ANIMAL_H
#define ANIMAL_H

// Abstraction: Abstract base class with a pure virtual function.
// No outside code can see HOW display() works — only THAT it exists.
class Animal {
public:
    // Pure virtual function — every subclass MUST implement this.
    virtual void display() = 0;

    // Virtual destructor — required when using polymorphism with pointers.
    virtual ~Animal() {}
};

#endif // ANIMAL_H
