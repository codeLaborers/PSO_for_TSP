#ifndef VELOCITYOP_H
#define VELOCITYOP_H

// 离散的， 速度的变换其实就是排列的变化，排列的变化是交换，prob是交换的概率
struct VelocityOp
{
    int i, j;
    double prob;
};

#endif