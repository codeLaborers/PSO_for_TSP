struct StopCriteria
{
    int max_iters;
    int stall_iters = 200;
    double tol = 1e-9;
};