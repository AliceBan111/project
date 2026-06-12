#include "path_dependent_up_and_out_put.h"

PathDependentUpAndOutPut::PathDependentUpAndOutPut(
    const MJArray &look_at_times_,
    double delivery_time_,
    const PayOffBridge &the_payoff_,
    double barrier_)
    : PathDependent(look_at_times_),
      delivery_time(delivery_time_),
      the_payoff(the_payoff_),
      barrier(barrier_)
{
}

unsigned long PathDependentUpAndOutPut::max_number_of_cash_flows() const
{
    return 1UL;
}

MJArray PathDependentUpAndOutPut::possible_cash_flow_times() const
{
    MJArray times(1UL);
    times[0] = delivery_time;
    return times;
}

unsigned long PathDependentUpAndOutPut::cash_flows(
    const MJArray &spot_values,
    std::vector<CashFlow> &generated_flows) const
{
    generated_flows[0].time_index = 0UL;

    // The option is knocked out if the simulated price reaches the upper barrier.
    for (unsigned long i = 0; i < spot_values.size(); ++i)
    {
        if (spot_values[i] >= barrier)
        {
            generated_flows[0].amount = 0.0;
            return 1UL;
        }
    }

    // If the barrier survives, the option pays the European put payoff at maturity.
    generated_flows[0].amount = the_payoff(spot_values[spot_values.size() - 1]);
    return 1UL;
}

PathDependent *PathDependentUpAndOutPut::clone() const
{
    return new PathDependentUpAndOutPut(*this);
}
