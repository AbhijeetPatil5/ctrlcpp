#include <iomanip>
#include <iostream>
#include <format>
#include "ctrlcpp/simulation/ODESolver.hpp"

int main() {
    const double m = 1.0; // mass of the object
    const double c = 0.5; // damping coefficient
    const double k = 4.0; // spring constant
    const double F = 1.0; // external force
    const double dt = 0.001; // time step
    const double t_end = 10.0; // end time

    double x1 = 0.0; // initial position
    double x2 = 0.0; // initial velocity

    std::cout << std::format("{:>16}, {:>16}, {:>16}\n", "t", "x1 (position)", "x2 (velocity)");

    for (double t = 0.0; t <= (t_end + 1e-6); t += dt) {
        std::cout << std::format("{:>16.6f}, {:>16.6f}, {:>16.6f}\n", t, x1, x2);
        const double dx1 = x2;
        const double dx2 = (F - c*x2 - k*x1) / m;

        x1 = ctrlcpp::simulation::eulerStepScalar(x1, dx1, dt);
        x2 = ctrlcpp::simulation::eulerStepScalar(x2, dx2, dt);
    }

    return 0;
}