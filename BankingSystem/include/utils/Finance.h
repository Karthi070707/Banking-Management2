#pragma once
#include <vector>
#include <cmath>

namespace utils {

// Compute monthly EMI for given principal, annual interest rate (percent), and term in months.
inline double computeEMI(double principal, double annualRatePercent, int months) {
    if (months <= 0) return 0.0;
    double monthlyRate = annualRatePercent / 12.0 / 100.0;
    if (monthlyRate == 0.0) return principal / months;
    double r = monthlyRate;
    double numerator = principal * r * std::pow(1.0 + r, months);
    double denominator = std::pow(1.0 + r, months) - 1.0;
    if (denominator == 0.0) return principal / months;
    return numerator / denominator;
}

} // namespace utils
