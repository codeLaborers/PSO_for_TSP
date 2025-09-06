#ifndef TSPEVALUATOR_H
#define TSPEVALUATOR_H

#include <bits/stdc++.h>
#include "City.h"

using namespace std;

// TSPEvaluator 求值程序
class TSPEvaluator
{
private:
    vector<City> cities_;
    vector<vector<double>> dist_;
    void buildDistanceMatrix();

public:
    explicit TSPEvaluator(vector<City> cities);
    double distance(int a, int b);
    double tourLength(const vector<int> &perm) const;
    int n() const;
};

#endif