#include <iomanip>
#include <iostream>
#include <format>
#include "ctrlcpp/core/Types.hpp"
#include "ctrlcpp/simulation/ODESolver.hpp"
#include "ctrlcpp/plot/CSV.hpp"
#include "plants.hpp"

int main() {
    const ctrlcpp::Real dt = 0.001; // time step
    const ctrlcpp::Real t_end = 10.0; // end time
    const ctrlcpp::Index N = static_cast<ctrlcpp::Index>((t_end/dt) + 0.5) + 1;

    const plants::ABCD s = plants::massSpringDamper();

    ctrlcpp::Vector x(2);      // 2 row column vector [x1(position); x2(velocity)]
    ctrlcpp::Vector dx(2);
    ctrlcpp::Vector u(1);
    ctrlcpp::Vector t(N);
    ctrlcpp::Matrix X(N, 2);

    x << 0.0, 0.0;
    u << 1.0;

    std::cout << std::format("{:>16}, {:>16}, {:>16}\n", "t", "x1 (position)", "x2 (velocity)");

    for (ctrlcpp::Index k = 0; k < N; ++k) {
        t(k)        = static_cast<ctrlcpp::Real>(k) * dt;
        X.row(k)    = x.transpose();

        std::cout << std::format("{:>16.6f}, {:>16.6f}, {:>16.6f}\n", t(k), x(0), x(1));

        dx  = (s.A * x) + (s.B * u);
        x   = x + (dx * dt);
    }

    ctrlcpp::plot::writeCSV("msd_eigen.csv", {"t", "x1", "x2"}, t, X);

    return 0;
}