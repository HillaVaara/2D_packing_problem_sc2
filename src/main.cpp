#include <iostream>
#include <fstream>
#include <vector>
#include "algorithm.h"
#include "rectangulars.h"
#include "operations.h"

void print_configs(const char* filename, struct Rec &recs);

int main()
{   
    struct Rec recs;
    struct Simu_params simu;
    // Getting input values
    std::ifstream file("run/input.txt");
    file >> simu.rec_number; // number of rectangulars
    file >> simu.box_lenght;
    file >> simu.control_param; // = c
    file >> simu.c_min;
    file >> simu.cooling_param; // = alpha
    file >> simu.i_max;
    // Creating the initial configuration
    bool overlap_check = true;
    while (overlap_check == true) //a candidate for the initial configuration is created as many times as necessary to produce one with no overlap
    {
        overlap_check = false;
        initialize(simu.rec_number, simu.box_lenght, recs);
        for (int l = 0; l < simu.rec_number; l++)
        {
            if (overlap(l, false, recs) == true){ //for loop interrupted as soon as overlap detected and the simulation goes back to generating an initial config.
                overlap_check = true;
                break;
            }
        }
    }
    // Print initial configurations to output file
    print_configs("run/initial_output.txt", recs);
    // Run the algorithm
    int step_counter = 0;
    std::ofstream footprint_file("run/footprints_output.txt"); // Opens the outputfile for footprint function's values and simulation steps
    while (simu.control_param >= simu.c_min) // loops the algorithm until control param. is below the minimum
    {
        algorithm_steps(simu, recs);
        if (step_counter % simu.i_max == 0){
            simu.control_param *= simu.cooling_param;
        }
        footprint_file << step_counter << " " << footprint(recs) << "\n";
        step_counter += 1;
    }
    footprint_file.close();
    // Print final configurations to output file
    print_configs("run/final_output.txt", recs);
}

void print_configs(const char* filename, struct Rec &recs)
{   
    std::ofstream file(filename);
    file << "x y width height\n"; // Header printed into a config. output file
    for (int k = 0; k < recs.position_x.size(); k++)
    {
        file << recs.position_x[k] << " " << recs.position_y[k] << " " << recs.width[k] << " " << recs.height[k] << "\n";
    }
    file.close();
}