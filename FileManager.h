#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include "Pet.h"

using namespace std;

// FileManager handles all file I/O so other classes stay clean (SRP).
// All methods are static — no object needs to be created to use them.
class FileManager {
public:
    // Write every pet to petsLists.txt (one record per line)
    static void save(const vector<Pet>& pets);

    // Read petsLists.txt and fill the vector; does nothing if file is missing
    static void load(vector<Pet>& pets);
};

#endif // FILEMANAGER_H
