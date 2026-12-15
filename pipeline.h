#ifndef PIPELINE_H 
//Include/Header Guard
#define PIPELINE_H
#pragma once 
#include <iostream>
#include <string>
using namespace std;
enum Stage {
    IF,
    ID,
    EX, 
    MEM,
    WB
};

struct PipelineStep {
    Stage stage = IF; 
    int numCycle = 0;
    int totalExCycles = 0; 
    int instIndex = -1; 
    int instExCycles = 0;
    int result = 0;
    int address = 0;
    int intResult = 0; 
    int memResult = 0; 
    int valueStore = 0; 
    double fpResult = 0.0;
    int memCycleCounter = -1; 
    bool branchResult = false;  
    bool validCycle = false;
    bool predictedTaken = false;
    int targetAddress = -1;
    int incrementInstAddress = -1; 
};

struct Pipeline {
    PipelineStep IF;
    PipelineStep ID;
    PipelineStep EX;
    PipelineStep MEM;
    PipelineStep WB; 
};
#endif