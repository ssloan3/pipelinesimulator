#include <iostream>
#include <string>
#include "RegisterFile.h"
using namespace std;
// Author Name: Skye Sloan
// Initializes the integer registers and floating point registers
RegisterFile::RegisterFile() {
    for (int i = 0; i < 32; i++) {
        integerReg[i] = 0; 
    }
    for (int i = 0; i < 32; i++) {
        fpReg[i] = 0.0; 
    }
}

void RegisterFile::writeToIntReg(int address, int valStore){
    // In the integer registers, $0 must always stay 0. 
    if (address != 0) {
        // Stores a value into an integer register address
        integerReg[address] = valStore; 
    }
}

int RegisterFile::readFromIntReg(int address) const {
    // Returns a value stored in an integer register at a certain address
    return integerReg[address]; 
}

void RegisterFile::writeTofpReg(int address, double valStore){
    // Stores a value into a floating point register address
    fpReg[address] = valStore;
}

double RegisterFile::readFromfpReg(int address) const {
    // Returns a value stored in a floating point register at a certain address
    return fpReg[address]; 
} 
// Outputs all values stored in the register file
void RegisterFile::dump() const {
    cout << "Floating Point Registers: " << endl;
    for (int i = 0; i < 32; i++) {
        cout << "F" << i << " = " << fpReg[i] << endl; 
    }
    cout << "Integer Registers: " << endl; 
    for (int i = 0; i < 32; i++) {
        cout << "$" << i << " = " << integerReg[i] << endl; 
    }
}