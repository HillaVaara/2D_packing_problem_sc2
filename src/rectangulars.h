#include <vector>

struct Rec
{
    std::vector <double> position_x;
    std::vector <double> position_y;
    std::vector <double> height; //in y-direction
    std::vector <double> width; //in x-direction
};

int initialize(int amount, double h, struct Rec &recs);
bool overlap(int index, bool all, struct Rec &recs);
double footprint(struct Rec &recs);