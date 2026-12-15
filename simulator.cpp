#include "simulator.h"
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream> 
#include <sstream>
#include <map> 
// Author Name: Skye Sloan
// Function prototypes
int intConvertHelper(string convertString);
int floatConvertHelper(string convertString);
pair<int,int> parsedPair(string& memLocate);

Instruction parseFunc(string line) {
    Instruction instruct; 
    // Need to remove the commas from the instructions when parsing. 
    for (unsigned int i = 0; i < line.size(); i++) {
        if (line[i] == ',') {
            line[i] = ' ';
        }
    }
    // Using stringstream to parse each line into tokens
    stringstream ss(line);
    // Starts by parsing the opcode
    string opcode;
    ss >> opcode;
    // Stores the opcode
    instruct.opcodeType = opcode;
    if (opcode == "SUB" || opcode == "ADD") {
        string rd;
        string rs;
        string rt;
        ss >> rd >> rs >> rt;
        // Parse the instruction into destiantion/source registers
        // and store them as member variables. 
        instruct.destination = intConvertHelper(rd);
        instruct.sourceOne = intConvertHelper(rs);
        instruct.sourceTwo = intConvertHelper(rt);
    } else if (opcode == "ADDI") {
        string rd;
        string rs;
        int immediate;
        ss >> rd >> rs >> immediate;
        instruct.destination = intConvertHelper(rd);
        instruct.sourceOne = intConvertHelper(rs);
        instruct.immValue = immediate;
    } else if (opcode == "LI") {
        string rd;
        int immediate;
        ss >> rd >> immediate;
        instruct.destination = intConvertHelper(rd);
        instruct.immValue = immediate;
    } else if (opcode == "SUB.D" || opcode == "ADD.D") {
        string fd;
        string fs;
        string ft;
        ss >> fd >> fs >> ft;
        instruct.destination = floatConvertHelper(fd);
        instruct.sourceOne = floatConvertHelper(fs);
        instruct.sourceTwo = floatConvertHelper(ft);
    } else if (opcode == "MUL.D" || opcode == "DIV.D") {
        string fd;
        string fs;
        string ft;
        ss >> fd >> fs >> ft;
        instruct.destination = floatConvertHelper(fd);
        instruct.sourceOne = floatConvertHelper(fs);
        instruct.sourceTwo = floatConvertHelper(ft);
    } else if (opcode == "L.D") {
        string fd;
        string memLocate;
        ss >> fd >> memLocate;
        // If the opcode is L.D, S.D, LW, SD, parse the memory location
        // as a pair into the offset and base register 
        pair<int, int> parsed = parsedPair(memLocate);
        instruct.destination = floatConvertHelper(fd);
        instruct.immValue = parsed.first;
        instruct.sourceOne = parsed.second;
    } else if (opcode == "S.D") {
        string fs;
        string memLocate;
        ss >> fs >> memLocate;
        pair<int, int> parsed = parsedPair(memLocate);
        instruct.sourceOne = floatConvertHelper(fs);
        instruct.immValue = parsed.first;
        instruct.sourceTwo = parsed.second;
    } else if (opcode == "BEQ" || opcode == "BNE") {
        string rs;
        string rt;
        string branching;
        ss >> rs >> rt >> branching;
        instruct.sourceOne = intConvertHelper(rs);
        instruct.sourceTwo = intConvertHelper(rt);
        // If the opcode is BNE, BEQ, or J, need to save a branch target 
        // to determine a possible branch
        instruct.branch = branching;
    } else if (opcode == "J") {
        string branching;
        ss >> branching;
        instruct.branch = branching;
    } else if (opcode == "LW") {
        string rd;
        string memLocate;
        ss >> rd >> memLocate;
        pair<int, int> parsed = parsedPair(memLocate);
        instruct.destination = intConvertHelper(rd);
        instruct.immValue = parsed.first;
        instruct.sourceOne = parsed.second;
    } else if (opcode == "SW") {
        string rs;
        string memLocate;
        ss >> rs >> memLocate;
        pair<int, int> parsed = parsedPair(memLocate);
        instruct.sourceOne = intConvertHelper(rs);
        instruct.sourceTwo = parsed.second;
        instruct.immValue = parsed.first;
    }
    return instruct;
}

// Helper function used in parsing the integer
// register string names by removing the register prefixes
// and converts them into register numbers.
int intConvertHelper(string convertString) {
    string converted = ""; 
    for (unsigned int i = 1; i < convertString.size(); i++) {
        converted += convertString[i];
    }
    return stoi(converted); 
}

// Helper function used in parsing the floating point
// register string names by removing the register prefixes
// and converts them into register numbers. 
int floatConvertHelper(string convertString) {
    string converted = ""; 
    for (unsigned int i = 1; i < convertString.size(); i++) {
        converted += convertString[i];
    }
    return stoi(converted); 
}

// Helper function for LW, SW, S.D, L.D 
// and stores a pair to an offset and base registers.
pair<int,int> parsedPair(string& memLocate) {
    // Converts the first number of the memory operand
    // and stores it as the offset 
    int storeOffset = stoi(memLocate); 
    // Finds the location of the dollar char in the memory operand
    int dollarChar = memLocate.find('$');
    // Goes one character after the dollar char and stores this 
    // value as the base. 
    int storeBase = 0; 
    string stripDollarChar = "";
    for (unsigned int i = dollarChar + 1; i < memLocate.size(); i++) {
        stripDollarChar += memLocate[i]; 
    }
    storeBase = stoi(stripDollarChar);
    return {storeOffset, storeBase}; 
}

void Simulator::loadProgram(const string& filename) {
    ifstream file(filename);
    // Prints error message if file wasn't found 
    if (!file) {
        cout << "Error opening file." << endl;
        return;
    }
    // Uses getline to load each instruction (line) from an input file
    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        // Checks for a control instruction, which always ends with a colon
        if (line.back() == ':') {
            string loopString = "";
            // Copies the LOOP (without the colon) 
            for (unsigned int i = 0; i < line.size() - 1; i++) {
                loopString += line[i];
            }
            // Stores the LOOP and the next instruction into a map so that the simulator knows where to jump during a branch execution 
            loopMap[loopString] = program.size();
        } else {
            // Parses non-control instructions normally
            Instruction instruct = parseFunc(line);
            program.push_back(instruct);
        }
    }
    printPipelineHelper(); 
}    

int Simulator::calcAddress(const Instruction& inst) {
    // Reads the base value stored in an integer register (sourceOne)
    int baseVal = regs.readFromIntReg(inst.sourceOne);
    // Adds the base value to the immediate value to compute
    // the address that LW, L.D, SW, S.D will use
    return baseVal + inst.immValue; 
}

int Simulator::memRead(int address){
    // Takes a memory address and read the value stored in memory 
    // at that address, returns the value
    return mainMem.readFromMem(address); 
}

void Simulator::memWrite(int address, int valStore){
    // Takes a memory address and a value to store and writes 
    // the value into memory according to the address. 
    mainMem.writeToMem(address, valStore); 
}

void Simulator::memStore(const Instruction& inst, int address) {
    // Reads in a value from an integer register (sourceOne)
    int valStore = regs.readFromIntReg(inst.sourceOne);
    // Writes the address and the value to store into memory
    mainMem.writeToMem(address, valStore); 
}

int Simulator::exIntALU(const Instruction& inst){
    // Reads values stored in the integer register
    int a = regs.readFromIntReg(inst.sourceOne);
    int b = regs.readFromIntReg(inst.sourceTwo);
    // Computes various arithmetic based on the opcode type
    if (inst.opcodeType == "SUB") {
        return a - b; 
    }
    if (inst.opcodeType == "ADD") {
        return a + b; 
    }
    if (inst.opcodeType == "ADDI") {
        return a + inst.immValue; 
    }
    if (inst.opcodeType == "LI") {
        return inst.immValue;
    }
    return 0; 
}

bool Simulator::exBoolALU(const Instruction& inst) {
    // Reads values stored in the integer register
    int a = regs.readFromIntReg(inst.sourceOne);
    int b = regs.readFromIntReg(inst.sourceTwo);
    // Computes a comparison based on the opcode type
    if (inst.opcodeType == "BEQ") {
        return a == b; 
    }
    if (inst.opcodeType == "BNE") {
        return a != b;
    }
    return false; 
}

double Simulator::exFPALU(const Instruction& inst) {
     // Reads values stored in the floating point register
    double a = regs.readFromfpReg(inst.sourceOne);
    double b = regs.readFromfpReg(inst.sourceTwo);
    // Computes various arithmetic based on the opcode type
    if (inst.opcodeType == "SUB.D") {
        return a - b; 
    }
    if (inst.opcodeType == "ADD.D") {
        return a + b; 
    }
    if (inst.opcodeType == "MUL.D") {
        return a * b; 
    }
    if (inst.opcodeType == "DIV.D") {
        return a / b; 
    }
    return 0.0; 
}

int Simulator::numExCycles(const Instruction& inst) {
    // FP MUL have 10 cycles
    if (inst.opcodeType == "MUL.D") {
        return 10;
    }
    // FP DIV have 40 cycles
    if (inst.opcodeType == "DIV.D") {
        return 40; 
    }
    // FP ADD and SUB have 2 cycles 
    if (inst.opcodeType == "ADD.D" || inst.opcodeType == "SUB.D") {
        return 2;
    }
    // Everything else is assumed to be 1 cycle
    return 1; 
}

void Simulator::fetchStage() {
    if (pipeline.IF.validCycle){
        return;
    }
    if (pcCount >= program.size()){
        return;
    }

    pipeline.IF.validCycle = true;
    pipeline.IF.instIndex = pcCount;
    // Update the pipeline with the if stage
    logPipeStage(pcCount, "if");

    Instruction& inst = program[pcCount];
    int incrementInst = pcCount + 1;
    int target = incrementInst;

    if (inst.opcodeType == "BNE" || inst.opcodeType == "BEQ") {
        // Loops through the loopMap and finds the index of the instruction 
        // that the loop corresponds to. 
        map<string, int>::iterator it = loopMap.find(inst.branch);
        if (it != loopMap.end()) {
            target = it->second;
        }
        // Determines whether a specific instruction branch might be taken
        bool branchTaken = predictor.findPredict(pcCount);
        // Stores the prediction
        pipeline.IF.predictedTaken = branchTaken;
        // Stores the index of the instruction to jump to if the branch is taken
        pipeline.IF.targetAddress = target;
        // If the branch isn't taken, this stores where execution would continue normally
        pipeline.IF.incrementInstAddress = incrementInst;
        // Chooses the next instruction to fetch
        if (branchTaken) {
            nextPC = target; 
        } else {
            nextPC = incrementInst; 
        }
    } else if (inst.opcodeType == "J") {
        // Loops through the loopMap and finds the index of the instruction 
        // that the loop corresponds to. 
        map<string, int>::iterator it = loopMap.find(inst.branch);
        if (it != loopMap.end()) {
            target = it->second;
        }
        // Implementation for branch predition
        // If a jump instruction is occuring, set the branch prediction to true
        pipeline.IF.predictedTaken = true;
        pipeline.IF.targetAddress = target;
        pipeline.IF.incrementInstAddress = incrementInst;
        nextPC = target;
    } else {
        nextPC = incrementInst;
    }
    pcCount = nextPC;
}
bool Simulator::checkHazardHelper(bool validCycle, int instIndex, const Instruction& inst) {
    if (!validCycle) {
        return false;
    } 
    Instruction& older = program[instIndex];
    if (older.destination == -1){
        return false;
    }
    bool isSourceOneFP = false;
    bool isSourceTwoFP = false;
    bool isDestinationFP = false; 
    // Checks the source one of the current register's opcode type
    if (inst.opcodeType == "ADD.D" || inst.opcodeType == "SUB.D" || inst.opcodeType == "MUL.D" || inst.opcodeType == "DIV.D" || inst.opcodeType == "S.D") {
        isSourceOneFP = true; 
    }
    // Checks the source two of the current register's opcode type
    if (inst.opcodeType == "ADD.D" || inst.opcodeType == "SUB.D" || inst.opcodeType == "MUL.D" || inst.opcodeType == "DIV.D") {
        isSourceTwoFP = true; 
    }
    // Checks the destination of the older register's opcode type
    if (older.opcodeType == "ADD.D" || older.opcodeType == "SUB.D" || older.opcodeType == "MUL.D" || older.opcodeType == "DIV.D" || older.opcodeType == "L.D") {
        isDestinationFP = true; 
    }
    // Hazard detected when the older instruction writes to a register that the current instruction reads from
    // and the source and register file are both FP registers. 
    if (inst.sourceOne != -1 && older.destination == inst.sourceOne && isDestinationFP == isSourceOneFP){
        return true;
    }
    if (inst.sourceTwo != -1 && older.destination == inst.sourceTwo && isDestinationFP == isSourceTwoFP){
        return true;
    }
    return false;
}

void Simulator::decodeStage() {
    // If there is no instruction in the IF state to decode
    if (!pipeline.IF.validCycle)
        return;
    // Log a stall if the ID stage is already busy 
    if (pipeline.ID.validCycle) {
        logPipeStage(pipeline.IF.instIndex, "stall");
        return;
    }
    // Copies the IF pipeline into the ID stage
    pipeline.ID = pipeline.IF;
    // Set the IF stage to false for the next instruction fetch
    pipeline.IF.validCycle = false;
    logPipeStage(pipeline.ID.instIndex, "id");
}

string Simulator::exLabel(const Instruction& inst, int numCycle) {
    // For FP ADD and FP SUB, label should return A + the cycle currently being executed
    if (inst.opcodeType == "ADD.D" || inst.opcodeType == "SUB.D") {
        return string("A") + to_string(numCycle);
    }
    // For FP MUL, label should return M + the cycle currently being executed
    if (inst.opcodeType == "MUL.D") {
        return string("M") + to_string(numCycle);
    }
    // For FP DIV, label should return D + the cycle currently being executed
    if (inst.opcodeType == "DIV.D") {
        return string("D") + to_string(numCycle);
    }
    return string("ex");
}

void Simulator::exStage() {
    if (pipeline.ID.validCycle && pipeline.EX.validCycle) {
        logPipeStage(pipeline.ID.instIndex, "stall");
    }
    // Move onto hazard detection when there's an instruction in ID stage
    // and the EX stage is empty 
    if (pipeline.ID.validCycle && !pipeline.EX.validCycle) {
        // Stores the instruction in the ID stage
        Instruction& idInst = program[pipeline.ID.instIndex];
        // Creates a stall in the ID stage against EX, MEM, and WB stages
        // Creates a stall if it depends on a value that hasn't been written yet
        if (checkHazardHelper(pipeline.EX.validCycle, pipeline.EX.instIndex, idInst)) {
            logPipeStage(pipeline.ID.instIndex, "stall");
            return; 
        }
        if (checkHazardHelper(pipeline.MEM.validCycle, pipeline.MEM.instIndex, idInst)) {
            logPipeStage(pipeline.ID.instIndex, "stall");
            return;
        }
        if (checkHazardHelper(pipeline.WB.validCycle, pipeline.WB.instIndex, idInst)) {
            logPipeStage(pipeline.ID.instIndex, "stall");
            return;
        }
        pipeline.EX = pipeline.ID;
        pipeline.ID.validCycle = false;
        pipeline.EX.validCycle = true;
        // Makes a reference to the index of the instruction in the EX stage 
        Instruction& inst = program[pipeline.EX.instIndex];
        // Returns the number of cycles this instruction needs
        pipeline.EX.instExCycles = numExCycles(inst);
        // Saves the number of cycles this instruction needs
        pipeline.EX.totalExCycles = pipeline.EX.instExCycles;
        // Starts a counting execution for these cycles
        pipeline.EX.numCycle = 1;
        // Performs the arithmetic of a particular instruction and stores the result 
        if (inst.opcodeType == "ADD" || inst.opcodeType == "ADDI" || inst.opcodeType == "SUB") {
            pipeline.EX.intResult = exIntALU(inst);
        }
        else if (inst.opcodeType == "MUL.D" || inst.opcodeType == "DIV.D" || inst.opcodeType == "ADD.D" || inst.opcodeType == "SUB.D") {
            pipeline.EX.fpResult = exFPALU(inst);
        }
        else if (inst.opcodeType == "BNE" || inst.opcodeType == "BEQ") {
            // Evaluates the branch prediction
            pipeline.EX.branchResult = exBoolALU(inst);
            // Store this actual outcome
            bool finalBranchResult = pipeline.EX.branchResult;
            // Store what the branch predictor had previously predicted
            bool predicted = pipeline.EX.predictedTaken;
            // Updates the stored prediction for the instruction
            predictor.newPredict(pipeline.EX.instIndex, finalBranchResult);
            // Comparison between what branch actually occured and what the branch predictor guessed
            if (finalBranchResult != predicted) {
                // Removes the instructions from the pipeline that are incorrect 
                pipeline.IF.validCycle = false;
                pipeline.ID.validCycle = false;
                // If the branch is taken, jump to the branch target
                // else continue to the next sequential instruction
                if (finalBranchResult) {
                    pcCount = pipeline.EX.targetAddress;
                } else {
                    pcCount = pipeline.EX.incrementInstAddress;
                }
            }
        }
        else if (inst.opcodeType == "L.D" || inst.opcodeType == "S.D" || inst.opcodeType == "LW" || inst.opcodeType == "SW") {
            pipeline.EX.address = calcAddress(inst);
        }
        else if (inst.opcodeType == "LI") {
            pipeline.EX.intResult = exIntALU(inst);
        }
    }

    if (pipeline.EX.validCycle) {
        Instruction& inst = program[pipeline.EX.instIndex];
        // Checks that there are still remaining execution cycles for the instruction
        if (pipeline.EX.instExCycles > 0) {
            // Formats the label for the instruction as it progresses through EX.
            string label = exLabel(inst, pipeline.EX.numCycle);
            logPipeStage(pipeline.EX.instIndex, label);
            pipeline.EX.numCycle++;
            pipeline.EX.instExCycles--;
        } else {
            // Runs into a stall when the instExCycles is 0, but the MEM stage is still occupied
            logPipeStage(pipeline.EX.instIndex, "stall");
        }

        // Move onto the MEM stage when the instExCycles is 0 and the MEM stage 
        // isn't processing any operations
        if (pipeline.EX.instExCycles == 0 && !pipeline.MEM.validCycle) {
            pipeline.MEM = pipeline.EX;
            pipeline.MEM.validCycle = true;
            pipeline.MEM.memCycleCounter = -1;
            pipeline.EX.validCycle = false;
        }
    }
}

void Simulator::memStage() {
    if (!pipeline.MEM.validCycle || pipeline.MEM.instIndex < 0) {
        return;
    }
  
    int memIndex = pipeline.MEM.instIndex;
    // Cast the program size to an int for range checking
    if (memIndex < 0 || memIndex >= (int)program.size()){
        return;
    }
    Instruction& inst = program[memIndex];
        bool accessMem = false; 
        if (inst.opcodeType == "S.D" || inst.opcodeType == "L.D" || inst.opcodeType == "LW" || inst.opcodeType == "SW"){
            accessMem = true; 
        }
    if (pipeline.MEM.memCycleCounter == -1) {
        // If an instruction accesses memory and this results in a cache hit,
        // the instruction spends 1 cycle in MEM
        // If an instruction results in a miss, the instruction will spend 3 cycles in MEM stage
        // because if the cache doesn't have the data, the processor has to access main memory. 
        if (accessMem) {
            bool hit = cache.hitCheck(pipeline.MEM.address);
            if (hit) {
                pipeline.MEM.memCycleCounter = 1;
            } else {
                pipeline.MEM.memCycleCounter = 3; 
                // Load the block from memory into the cache 
                cache.loadBlock(pipeline.MEM.address, mainMem); 
            }
        } else {
            // Instructions not involving memory only spend 1 cycle in the MEM stage
            pipeline.MEM.memCycleCounter = 1;
        }
    }
    logPipeStage(memIndex, "mem");
    pipeline.MEM.memCycleCounter--;

    if (pipeline.MEM.memCycleCounter > 0) {
        return; 
    }
    // Storing a floating point value into memory
    if (inst.opcodeType == "S.D") {
        // Adds the base and immediate value to compute the address
        int base = regs.readFromIntReg(inst.sourceTwo);  
        int computeAddress = base + inst.immValue;
        // Truncates the FP register value to an int for storage
        int valStore = (int)regs.readFromfpReg(inst.sourceOne);
        cache.writeData(computeAddress, valStore);
    // Storing an integer value into memory
    } else if (inst.opcodeType == "SW") {
        cache.writeData(pipeline.MEM.address, regs.readFromIntReg(inst.sourceOne));
    // Reading data from memory and storing it in the pipeline MEM stage
    } else if (inst.opcodeType == "L.D" || inst.opcodeType == "LW") {
        pipeline.MEM.memResult = cache.readData(pipeline.MEM.address);
    }

   if (pipeline.MEM.memCycleCounter == 0) {
        pipeline.WB = pipeline.MEM;
        pipeline.WB.validCycle = true;
        pipeline.MEM.validCycle = false;
    }
}

void Simulator::wbStage() {
    // Check that WB is the current stage
    if (!pipeline.WB.validCycle) {
        return;
    }
    Instruction& inst = program[pipeline.WB.instIndex];
    // Log the WB stage 
    logPipeStage(pipeline.WB.instIndex, "wb");
    // During the wb stage, this writes the result of the instruction to the correct
    // register (FP or int) depending on its opcode type. 
    if (inst.opcodeType == "MUL.D" || inst.opcodeType == "DIV.D" || inst.opcodeType == "ADD.D" || inst.opcodeType == "SUB.D") {
        regs.writeTofpReg(inst.destination, pipeline.WB.fpResult);
    } else if (inst.opcodeType == "ADD" || inst.opcodeType == "ADDI" || inst.opcodeType == "SUB") {
        regs.writeToIntReg(inst.destination, pipeline.WB.intResult);
    } else if (inst.opcodeType == "L.D") {
        regs.writeTofpReg(inst.destination, pipeline.WB.memResult);
    } else if (inst.opcodeType == "LW") {
        regs.writeToIntReg(inst.destination, pipeline.WB.memResult);
    } else if (inst.opcodeType == "LI") {
        regs.writeToIntReg(inst.destination, pipeline.WB.intResult);
    }
    // Set the wb cycle to false
    pipeline.WB.validCycle = false;
}

void Simulator::printRegisters() {
    regs.dump();   
}

void Simulator::printMem() {
    cache.flushHelper(mainMem);
    mainMem.dump();
}

void Simulator::runProgram() {
    cycle = 0;
    pcCount = 0;
    while(pcCount < program.size() || pipeline.IF.validCycle || pipeline.ID.validCycle || pipeline.EX.validCycle || pipeline.MEM.validCycle || pipeline.WB.validCycle) {
        wbStage();
        memStage(); 
        exStage(); 
        decodeStage();
        fetchStage(); 
        cycle++;    
    }
}

void Simulator::printPipelineHelper() {
    // Set the number of cycles to a high value so that
    // there's enough room to print the final pipeline. 
    int upperCycles = program.size() * 200; 
    // Manually builds a 2D vector
    for (unsigned int i = 0; i < program.size(); i++) {
        vector<string> rows; 
        for (int j = 0; j < upperCycles; j++) {
            rows.push_back("");
        }
        printingPipeline.push_back(rows);
    }
}

void Simulator::logPipeStage(unsigned int instIndex, const string& label) {
    if (instIndex < printingPipeline.size() && cycle < printingPipeline[instIndex].size() && printingPipeline[instIndex][cycle].empty()) {
        printingPipeline[instIndex][cycle] = label;
    }
}

void Simulator::printPipeline() {
    // Outputs the resulting finalized pipeline to the file FinalPipeline.txt
    ofstream out("FinalPipeline.txt");
    int latestCycle = 0;
    for (unsigned int i = 0; i < program.size(); i++) {
        for (int j = 0; j < cycle; j++) {
            // If the cell has a pipeling stage in it, update the latest cycle.
            if (!printingPipeline[i][j].empty()) {
                latestCycle = j;
            }
        }
    }
    for (unsigned int i = 0; i < program.size(); i++) {
        for (int j = 0; j <= latestCycle; j++) {
            // Aligns each stage of the pipeline neatly by giving each 
            // value its own 7 char slot 
            out << setw(7) << left << printingPipeline[i][j];
        }
        out << endl;
    } 
    out.close();
}