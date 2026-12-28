#include <cmath>
#include <iomanip>
#include <iostream>

double f(double x) {
    double s = std::sin(x);
    return 7 * s * s;
}

// На [2, 4] знак производной меняется с минуса на плюс у минимума.
// На [4, 6] есть только внутренний максимум, поэтому проверяем концы.
double recursive(double a, double b, double eps) {
    double mid = (a + b) / 2;
    if (b - a <= eps || mid == a || mid == b) return mid;
    if (std::sin(2 * mid) < 0) return recursive(mid, b, eps);
    return recursive(a, mid, eps);
}

double iterative(double a, double b, double eps) {
    while (b - a > eps) {
        double mid = (a + b) / 2;
        if (mid == a || mid == b) break;
        if (std::sin(2 * mid) < 0) a = mid;
        else b = mid;
    }
    return (a + b) / 2;
}

double best(double x) {
    for (double end : {2.0, 4.0, 6.0})
        if (f(end) < f(x)) x = end;
    return x;
}

int main() {
    double eps;
    std::cout << "Введите точность по x (например, 0.01): ";
    if (!(std::cin >> eps) || eps <= 0 || !std::isfinite(eps)) return 1;
    double r = best(recursive(2, 4, eps));
    double i = best(iterative(2, 4, eps));
    std::cout << std::setprecision(12)
              << "\nРекурсия: x = " << r << ", f(x) = " << f(r)
              << "\nЦикл: x = " << i << ", f(x) = " << f(i) << '\n';
}
