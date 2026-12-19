#include "rectangulars.h"
#include <iostream>
#include <random>
#include <chrono>

int initialize(int amount, double h, struct Rec &recs)
{
    double min_size = 1.0; //smallest value that the side of a rectangles can take
    double max_size = 3.0; //max. value
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count()); // seeds the random number generator
    std::uniform_real_distribution<> distr(0.0, h - min_size);
    // Generates the initial config. at random
    for (int i = 0; i < amount; i++)
    {
        double value_x = distr(generator);
        double value_y = distr(generator);
        std::uniform_real_distribution<> distr_width(min_size, std::min(h - value_x, max_size)); //min functions ensure the rectangles don't go out of the box
        std::uniform_real_distribution<> distr_height(min_size, std::min(h - value_y, max_size));
        double value_width = distr_width(generator);
        double value_height = distr_height(generator);
        if (i == 0)
        {
            recs.position_x = {value_x};
            recs.position_y = {value_y};
            recs.width = {value_width};
            recs.height = {value_height};
        }
        else
        {
            recs.position_x.push_back(value_x);
            recs.position_y.push_back(value_y);
            recs.width.push_back(value_width);
            recs.height.push_back(value_height);
        }
    }
    return 0;
}

// Compares rectangle with the given index to all/some (see line below) of the other rectangles
// all = true if you want to compare to all other recs, all = false if only to those with index larger than the given (the latter done during initialization for efficiency)
bool overlap(int index, bool all, struct Rec &recs)
{
    std::vector <double> x_range = {recs.position_x[index], recs.position_x[index] + recs.width[index]};
    std::vector <double> y_range = {recs.position_y[index], recs.position_y[index] + recs.height[index]};
    if (all == true){
        int j = 0;
    }
    else {
        int j = index + 1;
    }
    for (int j; j < recs.position_x.size(); j++)
    {
        bool x_status = false; //we set status = true if overlap is detected
        bool y_status = false;
        std::vector <double> candidate_x_range = {recs.position_x[j], recs.position_x[j] + recs.width[j]};
        std::vector <double> candidate_y_range = {recs.position_y[j], recs.position_y[j] + recs.height[j]};
        // Checks first for overlap in x-direction
        if ((x_range[0] < candidate_x_range[0] and candidate_x_range[0] < x_range[1]) or (x_range[0] < candidate_x_range[1] and candidate_x_range[1] < x_range[1])){
            x_status = true;
        }
        else if((x_range[0] < candidate_x_range[0] and candidate_x_range[1] < x_range[1]) or (candidate_x_range[0] < x_range[0] and x_range[1] < candidate_x_range[1])){
            x_status = true;
        }
        // Then y-direction
        if ((y_range[0] < candidate_y_range[0] and candidate_y_range[0] < y_range[1]) or (y_range[0] < candidate_y_range[1] and candidate_y_range[1] < y_range[1])){
            y_status = true;
        }
        else if((y_range[0] < candidate_y_range[0] and candidate_y_range[1] < y_range[1]) or (candidate_y_range[0] < y_range[0] and y_range[1] < candidate_y_range[1])){
            y_status = true;
        }
        // Overlap detected requires overlap in both dimensions:
        if (x_status == true and y_status == true)
        {
            return true; //as soon as any overlap is detected (between the rectangle at index and any one of the others)
        }
    }
    return false; //if no overlap is detected
}

// Computes the value of the footprint function
double footprint(struct Rec &recs)
{
    double x_min; // Variable for the x-coordinate of the left most rectangle
    double x_max; // Variable for the x-coordinate + width of the right most rectangle
    double y_min; // Same in y-direction
    double y_max;
    for (int k = 0; k < recs.position_x.size(); k++)
    {
        if (k == 0){
            x_min = recs.position_x[k];
            y_min = recs.position_y[k];
            x_max = recs.position_x[k] + recs.width[k];
            y_max = recs.position_y[k] + recs.height[k];
            continue;
        }
        if (recs.position_x[k] < x_min){
            x_min = recs.position_x[k];
        }
        if (x_max < recs.position_x[k] + recs.width[k]){
            x_max = recs.position_x[k] + recs.width[k];
        }
        if (recs.position_y[k] < y_min){
            y_min = recs.position_y[k];
        }
        if (y_max < recs.position_y[k] + recs.height[k]){
            y_max = recs.position_y[k] + recs.height[k];
        }
    }
    double w = x_max - x_min; // Total space the rectangles occupy horizontally
    double h = y_max - y_min; // and vertically
    return w * h; // returns the value = the area
}