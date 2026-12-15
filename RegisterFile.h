#ifndef REGISTERFILE_H 
//Include/Header Guard
#define REGISTERFILE_H
#include <iostream>
#include <string>
using namespace std;
class RegisterFile {
private:
    // For the int register range $0 - $32
    int integerReg[32] = {};
    // For the floating point register range F0 - F31
    double fpReg[32] = {};
public:
    RegisterFile(); 
    void writeToIntReg(int address, int valStore); 
    int readFromIntReg(int address) const; 
    void writeTofpReg(int address, double valStore);
    double readFromfpReg(int address) const; 
    void dump() const; 
};
#endif