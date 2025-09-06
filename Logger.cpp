#include "Logger.h"

void Logger::logIter(int it, double best)
{
    if (it % 50 == 0)
    {
        cerr << "[Iter] " << it << ", best = " << best << "\n";
    }
}