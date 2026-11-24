#ifndef ODESOLVER_HPP
#define ODESOLVER_HPP

namespace ctrlcpp::simulation {
    double eulerStepScalar(double y, double dydt, double dt);
}

#endif