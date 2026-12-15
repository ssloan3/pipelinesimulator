#ifndef INSTRUCTION_H 
#define INSTRUCTION_H
#include <iostream>
#include <string>
using namespace std;
#pragma once 
struct Instruction {
    string opcodeType;
    string branch;  
    int destination = -1;
    int sourceOne = -1; 
    int sourceTwo = -1; 
    int immValue = 0; 
};
#endif 