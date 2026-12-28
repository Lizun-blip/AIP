#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using Row = std::vector<double>;

double sum(const Row& row) {
    return std::accumulate(row.begin(), row.end(), 0.0);
}

int main() {
    int n, m;
    std::cout << "Введите число строк и столбцов, затем элементы матрицы:\n";
    if (!(std::cin >> n >> m) || n <= 0 || m <= 0) return 1;
    std::vector<Row> matrix(n, Row(m));
    for (auto& row : matrix)
        for (auto& value : row)
            if (!(std::cin >> value)) return 1;

    std::stable_sort(matrix.begin(), matrix.end(), [](const Row& a, const Row& b) {
        return sum(a) > sum(b);
    });
    for (const auto& row : matrix) {
        for (double value : row) std::cout << value << ' ';
        std::cout << '\n';
    }
}
