#include "Cache.h"
#include <iostream>
using namespace std;
// Author Name: Skye Sloan
CacheBlock::CacheBlock() {};
// Initializes the LRU Counter 
Cache::Cache() {
    for (int i = 0; i < SETS; i++) {
        for (int j = 0; j < BLOCKS; j++) {
            LRUCounter[i][j] = 0; 
        }
    }
}

int Cache::getSetPosition(int address) {
    // Converts a large address value into a valid
    // size in the memory array
    int validSize = address % SIZE;
    if (validSize < 0){
        validSize += SIZE;
    }
    // Matches the address to its proper 8 cache sets
    return validSize % SETS;
}

int Cache::getMemBlock(int address) {
    int validSize = address % SIZE;
    if (validSize < 0) {
        validSize += SIZE;
    }
    // Returns the mem block number that the address corresponds to 
    return validSize / SETS; 
}

void Cache::touchedLRU(int set, int way) {
    LRUCounter[set][way] = 0;
    for (int i = 0; i < BLOCKS; i++) {
        if (i != way){
            LRUCounter[set][i]++;
        } 
    }
}

bool Cache::hitCheck(int address) {
    // Finds the mem block number and set the address matches to
    int index = getSetPosition(address);
    int memBlockNum = getMemBlock(address);
    // If both the cache line is valid and the stored memory block matches the 
    // memory block number computed from the address, cache hit. 
    for (int way = 0; way < BLOCKS; way++) {
        if (cacheLine[index][way].validBit && cacheLine[index][way].memBlockNum == memBlockNum) {
            return true;
        }
    }
    // Cache miss
    return false;
}

int Cache::readData(int address) {
    int index = getSetPosition(address);
    int memBlockNum = getMemBlock(address);
    // If both the cache line is valid and the stored memory block matches the 
    // memory block number computed from the address, update the LRU (mark as recently used)
    for (int way = 0; way < BLOCKS; way++) {
        if (cacheLine[index][way].validBit && cacheLine[index][way].memBlockNum == memBlockNum) {
            touchedLRU(index, way); 
            // Returns the data of the cache line
            return cacheLine[index][way].dataVal;
        }
    }
    return -1;
}

void Cache::writeData(int address, int val) {
    int index = getSetPosition(address);
    int memBlockNum = getMemBlock(address);
    // If both the cache line is valid and the stored memory block matches the 
    // memory block number computed from the address, set the dirty bit to true 
    // and store the data of cache line. 
    // Update the touched LRU. 
    for (int way = 0; way < BLOCKS; way++) {
        if (cacheLine[index][way].validBit && cacheLine[index][way].memBlockNum == memBlockNum) {
            cacheLine[index][way].dirtyBit = true; 
            cacheLine[index][way].dataVal = val;
            touchedLRU(index, way); 
            return; 
        }
    }
}

void Cache::loadBlock(int address, MainMemory& mem) {
    int index = getSetPosition(address);
    int memBlockNum = getMemBlock(address);
    int validSize = address % SIZE;
    if (validSize < 0) {
        validSize += SIZE;
    }
    int wayReplacement = -1;
    // Checks for a cache line that hasn't been used
    for (int way = 0; way < BLOCKS; way++) {
        if (!cacheLine[index][way].validBit) {
            // If an empty line is found, store the index of the empty line
            wayReplacement = way;
            break;
        }
    }
    // If no empty line is found
    if (wayReplacement == -1) {
        int maxLRU = -1; 
        // Finds the LRU value that has the oldest acccess value
        for (int way = 0; way < BLOCKS; way++) {
            if (LRUCounter[index][way] > maxLRU) {
                maxLRU = LRUCounter[index][way]; 
                wayReplacement = way; 
            }
        }
        // Before removing a cache line, if it's been modified in the cache,
        // update its value. 
        if (cacheLine[index][wayReplacement].dirtyBit) {
            mem.writeToMem(cacheLine[index][wayReplacement].originAddress, cacheLine[index][wayReplacement].dataVal); 
        }
    }

    cacheLine[index][wayReplacement].dirtyBit = false;
    cacheLine[index][wayReplacement].validBit = true;
    cacheLine[index][wayReplacement].memBlockNum = memBlockNum;
    cacheLine[index][wayReplacement].dataVal = mem.readFromMem(address); 
    cacheLine[index][wayReplacement].originAddress = validSize;
    touchedLRU(index, wayReplacement);
}

void Cache::flushHelper(MainMemory& mem) {
    for (int s = 0; s < SETS; s++) {
        for (int w = 0; w < BLOCKS; w++) {
            // Loops through all cache locations and checks if the cache
            // has been modified but not written to memory (dirty)
            if (cacheLine[s][w].validBit && cacheLine[s][w].dirtyBit) {
                // Copies the updated cache data back to memory
                mem.writeToMem(cacheLine[s][w].originAddress, cacheLine[s][w].dataVal);
                cacheLine[s][w].dirtyBit = false;
            }
        }
    }
}


