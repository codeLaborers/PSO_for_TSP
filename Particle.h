#ifndef PARTICLE_H
#define PARTICLE_H

#include <bits/stdc++.h>
#include "Tour.h"
#include "VelocityOp.h"
#include "TSPEvaluator.h"
#include "PSOConfig.h"
using namespace std;

class Particle
{
private:
    Tour tour_;
    vector<VelocityOp> velocity_;
    vector<int> pbest_;                                         // 粒子历史最优解
    double fitness_ = numeric_limits<double>::infinity();       // 路径长度，初始化为无穷大
    double pbest_fitness_ = numeric_limits<double>::infinity(); // 粒子历史最优解对应的路径长度
public:
    Particle() = default;
    void initRandom(int n, mt19937 &rng);
    void evaluate(const TSPEvaluator &eval); // 计算适应度并更新个体最优
    void updateVelocityAndPosition(const vector<int> &gbest, const PSOConfig &cfg, mt19937 &rng);
    const vector<int> &position() const;
    const vector<int> &pbest() const;
    double fitness() const;
    double pbestFitness() const;
};

#endif