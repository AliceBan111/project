#include "barrier_pricers.h"
#include "antithetic.h"
#include "exotic_bs_engine.h"
#include "parameters.h"
#include "park_miller.h"
#include "path_dependent_up_and_out_put.h"
#include "payoff4.h"
#include "statistics_mc.h"
#include <cmath>
#include <vector>

namespace
{
MJArray make_monitoring_times(double expiry, unsigned long number_of_dates)
{
    MJArray times(number_of_dates);

    for (unsigned long i = 0; i < number_of_dates; ++i)
    {
        times[i] = (i + 1.0) * expiry / number_of_dates;
    }

    return times;
}

double read_mean_from_gatherer(const StatisticsMC &gatherer)
{
    std::vector<std::vector<double> > results = gatherer.get_results_so_far();
    return results[0][0];
}
}

unsigned long get_number_of_monitoring_dates(double expiry,
                                             unsigned long steps_per_year)
{
    return static_cast<unsigned long>(std::ceil(expiry * steps_per_year));
}

double price_up_and_out_put(double spot,
                            double strike,
                            double barrier,
                            double expiry,
                            double vol,
                            double r,
                            double d,
                            unsigned long number_of_paths,
                            unsigned long steps_per_year,
                            unsigned long seed)
{
    // The upper barrier is already touched at inception, so the option is worthless.
    if (spot >= barrier)
        return 0.0;

    unsigned long number_of_dates = get_number_of_monitoring_dates(expiry, steps_per_year);
    MJArray times = make_monitoring_times(expiry, number_of_dates);

    PayOffPut payoff(strike);
    PathDependentUpAndOutPut option(times, expiry, payoff, barrier);

    ParametersConstant vol_param(vol);
    ParametersConstant r_param(r);
    ParametersConstant d_param(d);

    StatisticsMean gatherer;

    RandomParkMiller generator(number_of_dates, seed);
    AntiThetic generator2(generator);

    ExoticBSEngine engine(option, r_param, d_param, vol_param, generator2, spot);
    engine.do_simulation(gatherer, number_of_paths);

    return read_mean_from_gatherer(gatherer);
}

double price_bear_put_spread(double spot,
                             double barrier,
                             double expiry,
                             double vol,
                             double r,
                             double d,
                             unsigned long number_of_paths,
                             unsigned long steps_per_year,
                             unsigned long seed,
                             double long_strike,
                             double short_strike)
{
    // Bear put spread value is long higher-strike put minus short lower-strike put.
    double long_put = price_up_and_out_put(spot, long_strike, barrier, expiry, vol, r, d,
                                           number_of_paths, steps_per_year, seed);
    double short_put = price_up_and_out_put(spot, short_strike, barrier, expiry, vol, r, d,
                                            number_of_paths, steps_per_year, seed);

    return long_put - short_put;
}
