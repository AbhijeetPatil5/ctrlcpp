#ifndef TYPES_HPP
#define TYPES_HPP

#include <Eigen/Dense>
#include <complex>
#include <limits>

namespace ctrlcpp {

    using Real                      = double;
    using Index                     = Eigen::Index;
    using Vector                    = Eigen::VectorXd;
    using RowVector                 = Eigen::RowVectorXd;
    using Matrix                    = Eigen::MatrixXd;
    using Complex                   = std::complex<Real>;
    using ComplexVector             = Eigen::VectorXcd;
    using ComplexMatrix             = Eigen::MatrixXcd;

    inline constexpr Real PI        = 3.141592653589793238462643383279502884;
    inline constexpr Real TWO_PI    = 2.0 * PI;
    inline constexpr Real EPS       = std::numeric_limits<Real>::epsilon();
    inline constexpr Real INF       = std::numeric_limits<Real>::infinity();

}

#endif