#ifndef PLANT_HPP
#define PLANT_HPP

#include "ctrlcpp/core/Types.hpp"

namespace plants {

struct ABCD {
    ctrlcpp::Matrix A, B, C, D;
};

inline ABCD thermal(ctrlcpp::Real tau = 2.0, ctrlcpp::Real K = 3.0) {
    ABCD s;
    s.A = ctrlcpp::Matrix(1, 1);
    s.B = ctrlcpp::Matrix(1, 1);
    s.C = ctrlcpp::Matrix(1, 1);
    s.D = ctrlcpp::Matrix(1, 1);

    s.A(0, 0) = (-1.0/tau);
    s.B(0, 0) = (K/tau);
    s.C(0, 0) = 1.0;
    s.D(0, 0) = 0.0;

    return s;
}

inline ABCD massSpringDamper(ctrlcpp::Real m = 1.0, ctrlcpp::Real c = 0.5, ctrlcpp::Real k = 4.0) {
    ABCD s;
    s.A = ctrlcpp::Matrix(2, 2);
    s.B = ctrlcpp::Matrix(2, 1);
    s.C = ctrlcpp::Matrix(1, 2);
    s.D = ctrlcpp::Matrix(1, 1);

    s.A <<  0.0,     1.0,
           (-k/m),  (-c/m);
    s.B <<  0.0,
            (1.0/m);
    s.C <<  1.0,    0.0;
    s.D <<  0.0;

    return s;
}

inline ABCD dcMotor(ctrlcpp::Real R = 1.0, ctrlcpp::Real L = 0.5, ctrlcpp::Real J = 0.01,
                    ctrlcpp::Real b = 0.1, ctrlcpp::Real Kt = 0.01, ctrlcpp::Real Kb = 0.01) {
    ABCD s;
    s.A = ctrlcpp::Matrix(2, 2);
    s.B = ctrlcpp::Matrix(2, 1);
    s.C = ctrlcpp::Matrix(1, 2);
    s.D = ctrlcpp::Matrix(1, 1);

    s.A <<  (-R/L), (-Kb/L),
            (Kt/J), (-b/J);
    s.B <<  (1.0/L),
            0.0;
    s.C <<  0.0,    1.0;
    s.D <<  0.0;

    return s;
}

inline ABCD doubleIntegrator() {
    ABCD s;
    s.A = ctrlcpp::Matrix(2, 2);
    s.B = ctrlcpp::Matrix(2, 1);
    s.C = ctrlcpp::Matrix(1, 2);
    s.D = ctrlcpp::Matrix(1, 1);

    s.A <<  0.0,    1.0,
            0.0,    0.0;
    s.B <<  0.0,
            1.0;
    s.C <<  1.0,    0.0;
    s.D <<  0.0;

    return s;
}

}

#endif