#include "barrier_pricers.h"
#include <iomanip>
#include <iostream>

int main()
{
    double spot = DEFAULT_SPOT;
    double barrier = DEFAULT_BARRIER;
    double expiry = DEFAULT_EXPIRY;
    double vol = DEFAULT_VOL;
    double r = DEFAULT_R;
    double d = DEFAULT_D;
    unsigned long paths = DEFAULT_PATHS;
    unsigned long steps_per_year = DEFAULT_STEPS_PER_YEAR;
    unsigned long seed = DEFAULT_SEED;

    double spread_price = price_bear_put_spread(spot, barrier, expiry, vol, r, d,
                                                paths, steps_per_year, seed);

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "bear put spread: " << spread_price << "\n";

    return 0;
}
