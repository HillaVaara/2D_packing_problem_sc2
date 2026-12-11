#include <iostream>
#include <string>
#include "rectangulars.h"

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
            overlap_check = overlap(l, recs);
            if (overlap_check == true){
                break;
            }
        }
    }
}