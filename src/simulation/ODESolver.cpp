#include "ctrlcpp/simulation/ODESolver.hpp"

namespace ctrlcpp::simulation {
    double eulerStepScalar(double y, double dydt, double dt) {
        return (y + dydt *dt);
    }
}