#include <iostream>
#include <string>
#include <fstream>
#include "rectangulars.h"
#include "operations.h"

void print_configs(const char* filename, struct Rec &recs);

int main(int argc, char *argv[])
{   
    double length;
    int N = std::stoi(argv[1]);
    if (argc > 2){
        length = std::stod(argv[2]);
    }
    else {
        length = N;
    }
    // Creating the initial configuration
    struct Rec recs;
    bool overlap_check = true;
    while (overlap_check == true) //A candidate for the initial config. is created as many times as necessary to produce one with no overlap.
    {
        // std::cout << "There is some overlap\n";
        initialize(N, length, recs);
        for (int l = 0; l < N; l++)
        {
            overlap_check = overlap(l, false, recs);
            if (overlap_check == true){
                break;
            }
        }
    }
    // Print initial configurations to output file
    print_configs("run/initial_output.txt", recs);
    // Print final configurations to output file
    print_configs("run/final_output.txt", recs);
}

void print_configs(const char* filename, struct Rec &recs)
{   
    std::ofstream file(filename);
    file << "x y width height\n";
    for (int k = 0; k < recs.position_x.size(); k++)
    {
        file << recs.position_x[k] << " " << recs.position_y[k] << " " << recs.width[k] << " " << recs.height[k] << "\n";
    }
    file.close();
}