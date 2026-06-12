#ifndef BARRIER_PRICERS_H
#define BARRIER_PRICERS_H

const double DEFAULT_SPOT = 110.0;
const double DEFAULT_VOL = 0.23;
const double DEFAULT_R = 0.05;
const double DEFAULT_D = 0.0;
const double DEFAULT_EXPIRY = 0.5;
const double DEFAULT_BARRIER = 130.0;
const double DEFAULT_LONG_STRIKE = 120.0;
const double DEFAULT_SHORT_STRIKE = 100.0;
const unsigned long DEFAULT_PATHS = 100000UL;
const unsigned long DEFAULT_STEPS_PER_YEAR = 252UL;
const unsigned long DEFAULT_SEED = 1UL;

double price_up_and_out_put(double spot = DEFAULT_SPOT,
                            double strike = DEFAULT_LONG_STRIKE,
                            double barrier = DEFAULT_BARRIER,
                            double expiry = DEFAULT_EXPIRY,
                            double vol = DEFAULT_VOL,
                            double r = DEFAULT_R,
                            double d = DEFAULT_D,
                            unsigned long number_of_paths = DEFAULT_PATHS,
                            unsigned long steps_per_year = DEFAULT_STEPS_PER_YEAR,
                            unsigned long seed = DEFAULT_SEED);

double price_bear_put_spread(double spot = DEFAULT_SPOT,
                             double barrier = DEFAULT_BARRIER,
                             double expiry = DEFAULT_EXPIRY,
                             double vol = DEFAULT_VOL,
                             double r = DEFAULT_R,
                             double d = DEFAULT_D,
                             unsigned long number_of_paths = DEFAULT_PATHS,
                             unsigned long steps_per_year = DEFAULT_STEPS_PER_YEAR,
                             unsigned long seed = DEFAULT_SEED,
                             double long_strike = DEFAULT_LONG_STRIKE,
                             double short_strike = DEFAULT_SHORT_STRIKE);

unsigned long get_number_of_monitoring_dates(double expiry,
                                             unsigned long steps_per_year);

#endif
