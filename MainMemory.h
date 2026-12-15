#ifndef MAINMEMORY_H 
#define MAINMEMORY_H
#pragma once 
#include <iostream>
#include <string>  
using namespace std;
class MainMemory {
private:
    static const int SIZE = 19;
    int memory[SIZE]; 
public:
    MainMemory();
    void writeToMem(int address, int valStore);
    int readFromMem(int address) const;
    void dump() const; 
}; 
#endif