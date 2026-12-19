#include "rectangulars.h"
#include "operations.h"
#include <iostream>
#include <random>
#include <chrono>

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