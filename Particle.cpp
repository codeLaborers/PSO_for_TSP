#include "Particle.h"

void Particle::initRandom(int n, mt19937 &rng)
{
    tour_.randomInit(n, rng);
    pbest_ = tour_.perm();
    fitness_ = numeric_limits<double>::infinity();
    pbest_fitness_ = numeric_limits<double>::infinity();
    velocity_.clear();
}

void Particle::evaluate(const TSPEvaluator &eval)
{
    fitness_ = eval.tourLength(tour_.perm());
    if (fitness_ < pbest_fitness_)
    {
        pbest_fitness_ = fitness_;
        pbest_ = tour_.perm();
    }
}

void Particle::updateVelocityAndPosition(const vector<int> &gbest, const PSOConfig &cfg, mt19937 &rng)
{
    // 均匀实数分布生成器
    uniform_real_distribution<double> U(0.0, 1.0);

    // 计算变化
    auto toPbest = Tour::diffAsSwap(tour_.perm(), pbest_);
    auto toGbest = Tour::diffAsSwap(tour_.perm(), gbest);

    // 2) 组装新速度：
    //    v(t+1) = w * v(t)  ⊕  c1 * rand * (x->pbest)  ⊕  c2 * rand * (x->gbest)
    // 对离散情形：保留部分旧速度，并从 toPbest/toGbest 中按概率采样若干交换。
    vector<VelocityOp> newV;

    // 2.1 保留部分旧速度（按 w 的比例随机保留）
    // cfg.w 越大 → 保留下来的操作越多，新速度更接近旧速度。
    // cfg.w 越小 → 保留下来的操作越少，新速度“记忆”更少，更容易变化。
    for (const auto &op : velocity_)
    {
        if (U(rng) < cfg.w)
        {
            newV.push_back(op);
        }
    }

    // 2.2 吸引到个体最优（c1）
    for (auto [i, j] : toPbest)
    {
        if (U(rng) < cfg.c1 * U(rng))
        {
            newV.push_back({i, j, 1.0});
        }
    }

    // 2.3 吸引到全局最优（c2）
    for (auto [i, j] : toGbest)
    {
        if (U(rng) < cfg.c2 * U(rng))
        {
            newV.push_back({i, j, 1.0});
        }
    }

    // 2.4 可选：裁剪速度长度，避免过长（近似 vmax）,size_t表示unsigned long long
    size_t vmax_len = max<size_t>(1, (size_t)round((double)tour_.perm().size()));
    if (newV.size() > vmax_len)
    {
        shuffle(newV.begin(), newV.end(), rng);
        newV.resize(vmax_len);
    }

    // 去重（可选）：同一对(i,j)出现多次只保留一次
    sort(newV.begin(), newV.end(), [](const VelocityOp &a, const VelocityOp &b)
         {
        if(a.i != b.i) return a.i < b.i;
        return a.j < b.j; });
    newV.erase(unique(newV.begin(), newV.end(), [](const VelocityOp &a, const VelocityOp &b)
                      { return a.i == b.i && a.j == b.j; }),
               newV.end());

    velocity_ = move(newV);

    // 3) 位置更新：按概率应用交换序列
    vector<pair<int, int>> ap;
    for (auto &op : velocity_)
    {
        if (U(rng) < op.prob)
        {
            ap.emplace_back(op.i, op.j);
        }
    }
    tour_.applySwaps(ap);
    tour_.normalize();
}

const vector<int> &Particle::position() const
{
    return tour_.perm();
}

const vector<int> &Particle::pbest() const
{
    return pbest_;
}

double Particle::fitness() const
{
    return fitness_;
}

double Particle::pbestFitness() const
{
    return pbest_fitness_;
}