#include "Swarm.h"
#include "Logger.h"

static vector<City> loadCitiesFromStream(istream &is)
{
    vector<City> cities;
    string line;
    int autoId = 0;
    while (getline(is, line))
    {
        if (line.empty())
            continue;
        istringstream ss(line);
        City c{};
        c.id = autoId;
        if (!(ss >> c.x >> c.y))
        {
            ss.clear();
            ss.str(line);
            if (!(ss >> c.x >> c.y >> c.id))
                continue;
        }
        cities.push_back(c);
        autoId++;
    }
    return cities;
}

static vector<City> makeRandomCities(int n, unsigned seed = 123)
{
    mt19937 rng(seed);
    uniform_real_distribution<double> U(0.0, 1000.0);
    vector<City> cs;
    cs.reserve(n);
    for (int i = 0; i < n; i++)
    {
        cs.push_back({i, U(rng), U(rng)});
    }
    return cs;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    PSOConfig cfg;
    cfg.swarm_size = 80;  // TODO：可调
    cfg.max_iters = 1000; // TODO：可调
    cfg.w = 0.7;
    cfg.c1 = 1.6;
    cfg.c2 = 1.6; // TODO：可调

    vector<City> cities;
    if (argc > 1)
    {
        ifstream fin(argv[1]);
        if (!fin)
        {
            cerr << "Failed to open: " << argv[1] << "\n";
            return 1;
        }
        cities = loadCitiesFromStream(fin);
    }
    else
    {
        cities = makeRandomCities(30, 2025); // 默认 30 城市随机实例
    }

    TSPEvaluator evaluator(cities);
    Swarm swarm(evaluator, cfg);

    Logger logger;
    for (int it = 0; it < cfg.max_iters; ++it)
    {
        swarm.iterateOnce(it);
        logger.logIter(it, swarm.bestLength());
    }

    cout << fixed << setprecision(4);
    cout << "Best length: " << swarm.bestLength() << "\n";
    cout << "Best tour: ";
    for (int v : swarm.bestTour())
        cout << v << ' ';
    cout << "\n";

    return 0;
}