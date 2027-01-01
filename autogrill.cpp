#include <iterator>
#include <set>

using namespace std;

// posizioni degli autogrill aperti, sempre in ordine crescente
static set<long long> aperti;

void inizia()
{
    aperti.clear();
}

void apri(long long p)
{
    aperti.insert(p);
}

void chiudi(long long p)
{
    aperti.erase(p);
}

/*
    Il più vicino a p può essere solo uno tra:
    - il primo autogrill aperto in posizione >= p (lower_bound)
    - quello immediatamente precedente, in posizione < p
    A parità di distanza vince quello con il chilometro maggiore.
*/
long long chiedi(long long p)
{
    if (aperti.empty())
        return -1;

    auto dopo = aperti.lower_bound(p);
    if (dopo == aperti.begin())
        return *dopo;

    auto prima = prev(dopo);
    if (dopo == aperti.end())
        return *prima;

    return (*dopo - p <= p - *prima) ? *dopo : *prima;
}
