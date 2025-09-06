#include "TSPEvaluator.h"

void TSPEvaluator::buildDistanceMatrix()
{
    int n = (int)cities_.size();
    dist_.assign(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            double dx = cities_[i].x - cities_[j].x;
            double dy = cities_[i].y - cities_[j].y;
            double d = sqrt(dx * dx + dy * dy);
            dist_[i][j] = d;
        }
    }
}

// move : 把数据从原来的内存搬到现在的内存， 原来的内存没用了
TSPEvaluator::TSPEvaluator(vector<City> cities) : cities_(move(cities))
{
    buildDistanceMatrix();
}

double TSPEvaluator::distance(int a, int b)
{
    if (a > b)
    {
        swap(a, b);
    }
    return dist_[a][b];
}

double TSPEvaluator::tourLength(const vector<int> &perm) const
{
    double L = 0.0;
    for (size_t i = 0; i + 1 < perm.size(); i++)
    {
        L += dist_[perm[i]][perm[i + 1]];
    }
    L += dist_[perm.back()][perm.front()];
    return L;
}

int TSPEvaluator::n() const
{
    return (int)cities_.size();
}
