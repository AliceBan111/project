#ifndef PATH_DEPENDENT_UP_AND_OUT_PUT_H
#define PATH_DEPENDENT_UP_AND_OUT_PUT_H

#include "path_dependent.h"
#include "payoff_bridge.h"

class PathDependentUpAndOutPut : public PathDependent
{
public:
    PathDependentUpAndOutPut(const MJArray &look_at_times_,
                             double delivery_time_,
                             const PayOffBridge &the_payoff_,
                             double barrier_);

    virtual unsigned long max_number_of_cash_flows() const;
    virtual MJArray possible_cash_flow_times() const;
    virtual unsigned long cash_flows(const MJArray &spot_values,
                                     std::vector<CashFlow> &generated_flows) const;
    virtual ~PathDependentUpAndOutPut() {}
    virtual PathDependent *clone() const;

private:
    double delivery_time;
    PayOffBridge the_payoff;
    double barrier;
};

#endif
