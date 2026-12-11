#include "rectangulars.h"
#include <iostream>
#include <random>
#include <chrono>

int initialize(int amount, double h, struct Rec &recs)
{
    double min_size = 0.1; //smallest value that the side of a rectangular can take
    double max_size = h / 10.0; //maximum width and length is the length of the side of the box divided by 10
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_real_distribution<> distr(0.0, h - min_size);
    for (int i = 0; i < amount; i++)
    {
        double value_x = distr(generator);
        double value_y = distr(generator);
        std::uniform_real_distribution<> distr_width(0.0, std::min(h - value_x, max_size)); //min functions ensure the rectangulars don't go out of the box
        std::uniform_real_distribution<> distr_height(0.0, std::min(h - value_y, max_size));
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

bool overlap(int index, struct Rec &recs)
{
    std::vector <double> x_range = {recs.position_x[index], recs.position_x[index] + recs.width[index]};
    std::vector <double> y_range = {recs.position_y[index], recs.position_y[index] + recs.height[index]};
    for (int j = index + 1; j < recs.position_x.size(); j++)
    {
        bool x_status = false; //we set status = true if overlap is detected
        bool y_status = false;
        std::vector <double> candidate_x_range = {recs.position_x[j], recs.position_x[j] + recs.width[j]};
        std::vector <double> candidate_y_range = {recs.position_y[j], recs.position_y[j] + recs.height[j]};
        if ((x_range[0] < candidate_x_range[0] and candidate_x_range[0] < x_range[1]) or (x_range[0] < candidate_x_range[1] and candidate_x_range[1] < x_range[1])){
            x_status = true;
        }
        else if((x_range[0] < candidate_x_range[0] and candidate_x_range[1] < x_range[1]) or (candidate_x_range[0] < x_range[0] and x_range[1] < candidate_x_range[1])){
            x_status = true;
        }
        if ((y_range[0] < candidate_y_range[0] and candidate_y_range[0] < y_range[1]) or (y_range[0] < candidate_y_range[1] and candidate_y_range[1] < y_range[1])){
            y_status = true;
        }
        else if((y_range[0] < candidate_y_range[0] and candidate_y_range[1] < y_range[1]) or (candidate_y_range[0] < y_range[0] and y_range[1] < candidate_y_range[1])){
            y_status = true;
        }
        if (x_status == true and y_status == true)
        {
            return true; //as soon as any overlap is detected
        }
    }
    return false; //if no overlap is detected
}