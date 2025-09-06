#include "Tour.h"

Tour::Tour(vector<int> perm) : perm_(move(perm)) {}

const vector<int> &Tour::perm() const
{
    return perm_;
}

vector<int> &Tour::perm()
{
    return perm_;
}

// rng随机数，iota从0开始递增的整数序列
void Tour::randomInit(int n, mt19937 &rng)
{
    perm_.resize(n);
    iota(perm_.begin(), perm_.end(), 0);
    shuffle(perm_.begin(), perm_.end(), rng);
}

void Tour::normalize()
{
    if (perm_.empty())
        return;
    auto it = find(perm_.begin(), perm_.end(), 0);
    rotate(perm_.begin(), it, perm_.end());
}

vector<pair<int, int>> Tour::diffAsSwap(const vector<int> &from, const vector<int> &to)
{
    vector<pair<int, int>> swaps;
    vector<int> a = from;
    vector<int> pos(a.size());
    for (int i = 0; i < (int)a.size(); i++)
    {
        pos[a[i]] = i;
    }
    for (int i = 0; i < (int)a.size(); i++)
    {
        if (a[i] == to[i])
            continue;
        int j = pos[to[i]];
        swaps.emplace_back(i, j);
        swap(a[i], a[j]);
        pos[a[j]] = j;
        pos[a[i]] = i;
    }
    return swaps;
}

void Tour::applySwaps(const vector<pair<int, int>> &swaps)
{
    for (auto [i, j] : swaps)
    {
        if (i >= 0 && j >= 0 && i < (int)perm_.size() && j < (int)perm_.size())
        {
            swap(perm_[i], perm_[j]);
        }
    }
}