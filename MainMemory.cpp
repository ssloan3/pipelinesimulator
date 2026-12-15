#include <iostream>
#include "MainMemory.h"
#include <string>
// Author Name: Skye Sloan
using namespace std; 
MainMemory::MainMemory() {
    // Initializes the data memory according to the values in the project write up 
    int memArray[19] = {45,12,0,92,10,135,254,127,18,4,55,8,2,98,13,5,233,158,167}; 
    for (int i = 0; i < SIZE; i++) {
        memory[i] = memArray[i]; 
    }
}

int MainMemory::readFromMem(int address) const {
    int validSize = 0; 
    // Converts a large address value into a valid
    // size in the memory array.
    validSize = address % SIZE; 
    if (validSize < 0) {
        validSize += SIZE; 
    }
    // Returns the valid value stored at the index of valid size
    return memory[validSize];
}

void MainMemory::writeToMem(int address, int valStore) {
    int validSize = 0; 
    validSize = address % SIZE;
    if (validSize < 0) {
        validSize += SIZE; 
    }
    // Stores the value to write to memory at the index of valid size
    memory[validSize] = valStore; 
}

// Outputs all values stored in the memory
void MainMemory::dump() const {
    cout << "Memory: " << endl; 
    for (int i = 0; i < SIZE; i++) {
        cout << i << ": " << memory[i] << endl; 
    }
}