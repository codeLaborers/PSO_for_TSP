#ifndef PSOCONFIG_H
#define PSOCONFIG_H

struct PSOConfig
{
    int swarm_size = 50;
    int max_iters = 1000;
    double w = 0.7;    // 惯性权重
    double c1 = 1.5;   // 个体认知学习因子
    double c2 = 1.5;   // 群体社会学习因子
    double vmax = 1.0; // 速度裁剪（对离散 PSO 用作长度/概率裁剪）
    unsigned seed = 42;
};

#endif