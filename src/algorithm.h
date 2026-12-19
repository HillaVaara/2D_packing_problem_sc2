struct Simu_params
{
    double control_param;
    double box_lenght;
    double rec_number;
    double c_min;
    double cooling_param;
    int i_max;
};

void algorithm_steps(struct Simu_params &simu, struct Rec &recs);
double delta_footprint(double old, double candidate);
bool decision(double footprint_change, struct Simu_params &simu);