#include <random>
#include <chrono>
#include "algorithm.h"
#include "operations.h"

void algorithm_steps(struct Simu_params &simu, struct Rec &recs)
{
    // Chooses which operation to do at random
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count()); // seeds the random number generator
    std::uniform_real_distribution<> which_operation(0, 3);
    int op = which_operation(generator);
    // Calls the chosen function corresponding to the chosen operation
    if (op == 0){
        move(recs, simu);
    }
    else if (op == 1){
        rotate(recs, simu);
    }
    else {
        swap(recs, simu);
    }
}

// Calculates the change in the footprint (algorithm step 5)
double delta_footprint(double old, double candidate)
{
    return candidate - old;
}

// If an operation is performed without producing overlap, this function decides whether it's accepted (algorithm steps 6 and 7)
bool decision(double footprint_change, struct Simu_params &simu)
{
    std::mt19937_64 generator(std::chrono::system_clock::now().time_since_epoch().count()); // seeds the random number generator
    std::uniform_real_distribution<> accept_distr(0.0, 1.0);
    if (accept_distr(generator) < exp(-footprint_change / simu.control_param)){
        return true; // if update accepted
    }
    return false; // if update rejected
}