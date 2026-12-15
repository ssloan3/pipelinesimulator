CXX = g++
CXXFLAGS = -Wall

project: simulator.o MainMemory.o RegisterFile.o Cache.o BranchPredictor.o project.cpp
	$(CXX) $(CXXFLAGS) simulator.o MainMemory.o RegisterFile.o Cache.o BranchPredictor.o project.cpp -o project

simulator.o: simulator.cpp simulator.h MainMemory.h RegisterFile.h Cache.h Pipeline.h Instruction.h BranchPredictor.h
	$(CXX) $(CXXFLAGS) -c simulator.cpp

MainMemory.o: MainMemory.cpp MainMemory.h
	$(CXX) $(CXXFLAGS) -c MainMemory.cpp

RegisterFile.o: RegisterFile.cpp RegisterFile.h
	$(CXX) $(CXXFLAGS) -c RegisterFile.cpp

Cache.o: Cache.cpp Cache.h
	$(CXX) $(CXXFLAGS) -c Cache.cpp

BranchPredictior.o: BranchPredictor.cpp BranchPredictor.h
	$(CXX) $(CXXFLAGS) -c BranchPredictor.cpp

clean:
	rm -f *.o
	rm -f project
	rm -f *~

run:
	./project