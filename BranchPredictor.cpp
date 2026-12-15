#include "BranchPredictor.h"
// Author Name: Skye Sloan
void BranchPredictor::newPredict(int instIndex, bool actualPredict) {
    // Resizes the prediction vector to adjust to a new size 
    if (instIndex >= predictionVector.size()) {
        predictionVector.resize(instIndex + 1, true);  
    }
    // Finds the current prediction for an instruction
    bool currPredict = findPredict(instIndex);
    // If the two predictions don't match, update the vector
    // with the correct outcome
    if (currPredict != actualPredict) {
        predictionVector[instIndex] = actualPredict;
    }
}

bool BranchPredictor::findPredict(int instIndex){
    // Checks if the instruction index is out of range
    if (instIndex >= predictionVector.size()) {
        return true; 
    }
    // Returns the stored prediction for an instruction
    return predictionVector[instIndex]; 
}
