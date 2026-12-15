#include <iostream>
#include <string>
#include "simulator.h"
using namespace std; 
// Author Name: Skye Sloan
int main(){
    string filename;
    cout << "Enter the instruction file: " << endl;
    cin >> filename; 
    Simulator simulator; 
    simulator.loadProgram(filename); 
    simulator.runProgram();
    simulator.printPipeline();
    simulator.printRegisters(); 
    simulator.printMem();
    return 0; 
}