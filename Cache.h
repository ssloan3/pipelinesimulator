#ifndef CACHE_H
#define CACHE_H
#include <iostream>
#include "MainMemory.h"
using namespace std; 
struct CacheBlock {
    bool validBit = false;
    bool dirtyBit = false; 
    int memBlockNum = -1; 
    int dataVal = 0; 
    int wayReplacement = -1; 
    int originAddress = -1; 
    CacheBlock(); 
}; 
class Cache {
private:
    int cacheAccessedCounter = 0;
    static const int SIZE = 19; 
    static const int SETS = 8; 
    static const int BLOCKS = 2;
    CacheBlock cacheLine[SETS][BLOCKS]; 
    int LRUCounter[SETS][BLOCKS] = {};
    int getMemBlock(int address);
    int getSetPosition(int address);
    void touchedLRU(int set, int way); 
public: 
    Cache();
    int readData(int address);
    void writeData(int address, int value);
    void loadBlock(int address, MainMemory& mem); 
    bool hitCheck(int address); 
    void flushHelper(MainMemory& mem); 
};
#endif