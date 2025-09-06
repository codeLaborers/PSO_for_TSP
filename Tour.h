#ifndef TOUR_H
#define TOUR_H

#include <bits/stdc++.h>
using namespace std;

class Tour
{
private:
    vector<int> perm_;

public:
    Tour() = default;
    explicit Tour(vector<int> perm);
    const vector<int> &perm() const;
    vector<int> &perm();
    void randomInit(int n, mt19937 &rng);
    void normalize();
    static vector<pair<int, int>> diffAsSwap(const vector<int> &from, const vector<int> &to);
    void applySwaps(const vector<pair<int, int>> &swaps);
};

#endif