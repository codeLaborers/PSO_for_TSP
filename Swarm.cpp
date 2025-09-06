#include "Swarm.h"

void Swarm::updateGlobalBest()
{
    for (auto &p : particles_)
    {
        if (p.pbestFitness() < gbest_fitness_)
        {
            gbest_fitness_ = p.pbestFitness();
            gbest_ = p.pbest();
        }
    }
}

Swarm::Swarm(const TSPEvaluator &eval, PSOConfig cfg)
    : eval_(eval), cfg_(cfg), rng_(cfg.seed)
{
    particles_.resize(cfg_.swarm_size);
    for (auto &p : particles_)
    {
        p.initRandom(eval_.n(), rng_);
    }
    for (auto &p : particles_)
    {
        p.evaluate(eval_);
    }
    updateGlobalBest();
}

void Swarm::iterateOnce(int iter)
{
    for (auto &p : particles_)
    {
        p.updateVelocityAndPosition(gbest_, cfg_, rng_);
        p.evaluate(eval_);
        if (p.pbestFitness() < gbest_fitness_)
        {
            gbest_ = p.pbest();
            gbest_fitness_ = p.pbestFitness();
        }
    }
}

void Swarm::run()
{
    for (int it = 0; it < cfg_.max_iters; it++)
    {
        iterateOnce(it);
    }
}

const vector<int> &Swarm::bestTour() const
{
    return gbest_;
}

double Swarm::bestLength() const
{
    return gbest_fitness_;
}