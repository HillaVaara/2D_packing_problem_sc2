#include "rectangulars.h"
#include "operations.h"
#include "algorithm.h"
#include <random>
#include <chrono>
#include <vector>

double choose_rec(struct Rec &recs) // Chooses one rectangular at random
{
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_real_distribution<> distr(0, recs.position_x.size());
    return distr(generator);
}

// Moving a rectangular in x- or y-direction
bool move(struct Rec &recs, struct Simu_params &simu)
{
    bool check = true; // Switched to false if update produces overlap
    double old_footprint = footprint(recs); // Stores the footprint value before the update
    int chosen_rec = choose_rec(recs); // Chooses one rec. at random
    // Choosing what direction to move the rectangular to + how much
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_real_distribution<> distr_dir(1, 3);
    int dir = distr_dir(generator);
    double old_coordinate;
    if (dir == 1){ // x-direction
        old_coordinate = recs.position_x[chosen_rec];
        std::uniform_real_distribution<> distr_location(0, simu.box_lenght - recs.width[chosen_rec]);
        double new_coordinate = distr_location(generator);
        recs.position_x[chosen_rec] = distr_location(generator);
        if (overlap(chosen_rec, true, recs) == true){
            check = false;
        }
    }
    else if (dir == 2){ // y-direction
        old_coordinate = recs.position_y[chosen_rec];
        std::uniform_real_distribution<> distr_location(0, simu.box_lenght - recs.height[chosen_rec]);
        double new_coordinate = distr_location(generator);
        recs.position_y[chosen_rec] = distr_location(generator);
        if (overlap(chosen_rec, true, recs) == true){
            check = false;
        }
    }
    double new_footprint = footprint(recs); // computes the footprint after the update
    if (check == false or decision(delta_footprint(old_footprint, new_footprint), simu) == false){
        // if there is overlap or the algorithm rejects update
        // The configuration is restored as if the update never occured
        if (dir == 1){
            recs.position_x[chosen_rec] = old_coordinate;
        }
        else {
            recs.position_y[chosen_rec] = old_coordinate;
        }
        return false;
    }
    return true;
}

bool rotate(struct Rec &recs, struct Simu_params &simu)
{
    bool check = true; // Switched to false if update produces overlap
    double old_footprint = footprint(recs);
    int chosen_rec = choose_rec(recs);
    // Store current coordinates, height and width
    double old_x = recs.position_x[chosen_rec];
    double old_y = recs.position_y[chosen_rec];
    double old_width = recs.width[chosen_rec];
    double old_height = recs.height[chosen_rec];
    // Rotate:
    recs.position_x[chosen_rec] = old_x + old_width/2 - old_height/2;
    recs.position_y[chosen_rec] = old_y + old_height/2 - old_width/2;
    recs.width[chosen_rec] = old_height;
    recs.height[chosen_rec] = old_width;
    if (overlap(chosen_rec, true, recs) == true){
        check = false;
    }
    double new_footprint = footprint(recs);
    if (check == false or decision(delta_footprint(old_footprint, new_footprint), simu) == false){
        // if there is overlap or the algorithm rejects update
        // The configuration is restored as if the update never occured
        recs.position_x[chosen_rec] = old_x;
        recs.position_y[chosen_rec] = old_y;
        recs.width[chosen_rec] = old_width;
        recs.height[chosen_rec] = old_height;
        return false;
    }
    return true;
}

bool swap(struct Rec &recs, struct Simu_params &simu)
{
    bool check = true;
    double old_footprint = footprint(recs);
    // The rectangulars to be swapped are chosen on random:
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
    // Both rectangulars are checked for overlap
    if (overlap(chosen_rec1, true, recs) == true){
        check = false;
    }
    else if (overlap(chosen_rec2, true, recs) == true){
        check = false;
    }
    double new_footprint = footprint(recs);
    if (check == false or decision(delta_footprint(old_footprint, new_footprint), simu) == false){
        // if there is overlap or the algorithm rejects update
        // The configuration is restored as if the update never occured
        recs.position_x[chosen_rec1] = old_coordinate1[0];
        recs.position_y[chosen_rec1] = old_coordinate1[1];
        recs.position_x[chosen_rec2] = old_coordinate2[0];
        recs.position_y[chosen_rec2] = old_coordinate2[1];
        return false;
    }
    return true;
}