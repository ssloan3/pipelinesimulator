Project Name: Pipeline Simulator
Author Name: Skye Sloan
Date: 7/3/2026
Operating System: Windows OS
Programming Language: C++ 
Instructions:
1. After downloading the ZIP file, copy the files over. 
2. Please keep the file names consistent with how they're already named in the unzipped file.
3. Make sure all files are in the same directory as the makefile.
4. There are three files called input.txt, input2.txt, input3.txt and these are the example
instruction files that can be run on the simulator.
5. Please copy these instruction files directly from the .txt file as provided 
and ensure that no extra whitespace or hidden characters (/r) are included.
 - Note: if running input.txt gives an infinite loop or gives incorrect results, then there are hidden characters
   in the loop. I couldn't figure out how to resolve this problem. 
6. The program can be compiled with the command:
    g++ -g -o project project.cpp simulator.cpp Cache.cpp MainMemory.cpp RegisterFile.cpp BranchPredictor.cpp
    (It might take a second to compile)
7. The program can then be run with the command: ./project 
8. When asked to "Enter the instruction file:" type input.txt, input2.txt, or input3.txt 
9. There should be no file errors and the Floating Point Registers, Integer Registers, and Memory
should all output into the terminal.
10. Notice there's a file called expectedOutput.txt. This is where the terminal output for each instruction 
file can be compared to what the actual values for each register and memory should be. 
11. Notice there's a file called FinalPipeline.txt. This is where the final pipeline for each of the input files 
gets outputted. You can check the resulting pipeline of the instruction files using this .txt file. 
12: Sources: 
- StringStream- https://www.geeksforgeeks.org/cpp/stringstream-c-applications/ 
- Maps in C++- https://www.geeksforgeeks.org/cpp/map-find-function-in-c-stl/ 
- setw() in C++- https://medium.com/@ryan_forrester_/using-setw-in-c-practical-guide-2ce6ce50fc7a 

