#ifndef BRANCHPREDICTOR_H
#define BRANCHPREDICTOR_H
#include <vector>
#include <string>
using namespace std;
class BranchPredictor {
private:
    vector<bool> predictionVector;
public:
void newPredict(int instIndex, bool actualPredict);
bool findPredict(int instIndex);
}; 
#endif 