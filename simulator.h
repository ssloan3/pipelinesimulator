#ifndef SIMULATOR_H 
#define SIMULATOR_H
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream> 
#include <sstream>
#include <map> 
#include "Instruction.h"
#include "pipeline.h"
#include "RegisterFile.h"
#include "MainMemory.h"
#include "BranchPredictor.h"
#include "Cache.h"
using namespace std;
class Simulator {
private:
    RegisterFile regs;
    MainMemory mainMem; 
    Cache cache; 
    BranchPredictor predictor; 
    vector<Instruction> program;
    map<string,int> loopMap;
    vector<vector<string>> printingPipeline;
    Pipeline pipeline; 
    int cycle;
    unsigned int nextPC;
    unsigned int pcCount; 
public:
    void loadProgram(const string& filename);
    void printPipeline();
    void printPipelineHelper(); 
    string exLabel(const Instruction& inst, int numCycle); 
    void logPipeStage(unsigned int instIndex, const string& label); 
    void printMem(); 
    void runProgram();
    void printRegisters();
    bool checkHazardHelper(bool validCycle, int instIndex, const Instruction& inst); 
    int calcAddress(const Instruction& inst);
    int memRead(int address);
    void memWrite(int address, int valStore); 
    void memStore(const Instruction& inst, int address); 
    int exIntALU(const Instruction& inst); 
    double exFPALU(const Instruction& inst); 
    bool exBoolALU(const Instruction& inst); 
    void fetchStage(); 
    void decodeStage();
    void exStage(); 
    int numExCycles(const Instruction& inst); 
    void memStage(); 
    void wbStage(); 
};  

#endif 