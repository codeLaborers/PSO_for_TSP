#ifndef SWARM_H
#define SWARM_H

#include <iostream>
#include "TSPEvaluator.h"
#include "PSOConfig.h"
#include "Particle.h"

using namespace std;

class Swarm
{
private:
    const TSPEvaluator &eval_;
    PSOConfig cfg_;
    mt19937 rng_;
    vector<Particle> particles_;
    vector<int> gbest_;
    double gbest_fitness_ = numeric_limits<double>::infinity();

    void updateGlobalBest();

public:
    Swarm(const TSPEvaluator &eval, PSOConfig cfg);
    void iterateOnce(int iter);
    void run();
    const vector<int> &bestTour() const;
    double bestLength() const;
};

#endif