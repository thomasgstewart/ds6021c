#include <Rcpp.h>
#include <cmath>
using namespace Rcpp;

// Internal sigmoid — not exported, invisible from R
static inline double sg(double z) {
    return 1.0 / (1.0 + std::exp(-z));
}

//' Generate an external dataset
//'
//' @param n Integer. Number of observations to generate.
//' @return A \code{data.frame} with columns \code{x1}, \code{x2},
//'   \code{x3}, and \code{y}.
//' @export
// [[Rcpp::export]]
DataFrame external_data(int n) {
    RNGScope rng;                          // honour R's RNG state

    NumericVector x1 = rnorm(n, 0.0, 1.0);
    NumericVector x2 = rnorm(n, 0.0, 1.0);
    NumericVector x3r = rbinom(n, 1, 0.4);

    // Convert x3 to integer for the output data frame
    IntegerVector x3(n);
    for (int i = 0; i < n; i++) x3[i] = (int)x3r[i];

    const double c0 = std::sqrt(5.0);

    NumericVector mu(n);
    for (int i = 0; i < n; i++) {
        mu[i] = c0 * sg(x1[i] + x3[i]) + c0 * sg(x2[i]) * x3[i];
    }

    NumericVector y(n);
    for (int i = 0; i < n; i++) y[i] = R::rnorm(mu[i], 1.0);

    return DataFrame::create(
        _["x1"] = x1,
        _["x2"] = x2,
        _["x3"] = x3,
        _["y"]  = y
    );
}
