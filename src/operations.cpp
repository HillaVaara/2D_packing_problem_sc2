#include "rectangulars.h"
#include "operations.h"
#include <iostream>
#include <random>
#include <chrono>
#include <vector>

double choose_rec(struct Rec &recs)
{
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count());
    // Choosing one rectangular at random:
    std::uniform_real_distribution<> distr(0, recs.position_x.size());
    return distr(generator);
}


bool move(struct Rec &recs, double box_length)
{
    int chosen_rec = choose_rec(recs);
    // Choosing what direction to move the rectangular to + how much
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_real_distribution<> distr_dir(1, 3); //1 -> in x-direction, 2 -> in y-direction
    int dir = distr_dir(generator);
    if (dir == 1){
        double old_coordinate = recs.position_x[chosen_rec];
        std::uniform_real_distribution<> distr_location(0, box_length - recs.width[chosen_rec]);
        double new_coordinate = distr_location(generator);
        recs.position_x[chosen_rec] = distr_location(generator);
        if (overlap(chosen_rec, true, recs) == true){
            recs.position_x[chosen_rec] = old_coordinate;
            return false;
        }
    }
    else if (dir == 2){
        double old_coordinate = recs.position_y[chosen_rec];
        std::uniform_real_distribution<> distr_location(0, box_length - recs.height[chosen_rec]);
        double new_coordinate = distr_location(generator);
        recs.position_y[chosen_rec] = distr_location(generator);
        if (overlap(chosen_rec, true, recs) == true){
            recs.position_y[chosen_rec] = old_coordinate;
            return false;
        }
    }
    return true;
}

bool rotate(struct Rec &recs)
{
    int chosen_rec = choose_rec(recs);
    // Store current coordinates, height and width
    double old_x = recs.position_x[chosen_rec];
    double old_y = recs.position_y[chosen_rec];
    double old_width = recs.width[chosen_rec];
    double old_height = recs.height[chosen_rec];
    recs.position_x[chosen_rec] = old_x + old_width/2 - old_height/2;
    recs.position_y[chosen_rec] = old_y + old_height/2 - old_width/2;
    recs.width[chosen_rec] = old_height;
    recs.height[chosen_rec] = old_width;
    if (overlap(chosen_rec, true, recs) == true){
        recs.position_x[chosen_rec] = old_x;
        recs.position_y[chosen_rec] = old_y;
        recs.width[chosen_rec] = old_width;
        recs.height[chosen_rec] = old_height;
        return false;
    }
    return true;
}

bool swap(struct Rec &recs)
{
    int chosen_rec1 = choose_rec(recs);
    int chosen_rec2 = choose_rec(recs);
    while (chosen_rec2 == chosen_rec1){
        chosen_rec2 = choose_rec(recs);
    }
    // Store current coordinates
    std::vector<double> old_coordinate1 = {recs.position_x[chosen_rec1], recs.position_y[chosen_rec1]};
    std::vector<double> old_coordinate2 = {recs.position_x[chosen_rec2], recs.position_y[chosen_rec2]};
    // Swap the coordinates
    recs.position_x[chosen_rec1] = old_coordinate2[0];
    recs.position_y[chosen_rec1] = old_coordinate2[1];
    recs.position_x[chosen_rec2] = old_coordinate1[0];
    recs.position_y[chosen_rec2] = old_coordinate1[1];
    if (overlap(chosen_rec1, true, recs) == true){
        // Return the original recs back to original places
        recs.position_x[chosen_rec1] = old_coordinate1[0];
        recs.position_y[chosen_rec1] = old_coordinate1[1];
        recs.position_x[chosen_rec2] = old_coordinate2[0];
        recs.position_y[chosen_rec2] = old_coordinate2[1];
        return false;
    }
    else if (overlap(chosen_rec2, true, recs) == true){
        // Return the original recs back to original places
        recs.position_x[chosen_rec1] = old_coordinate1[0];
        recs.position_y[chosen_rec1] = old_coordinate1[1];
        recs.position_x[chosen_rec2] = old_coordinate2[0];
        recs.position_y[chosen_rec2] = old_coordinate2[1];
        return false;
    }
    return true;
}