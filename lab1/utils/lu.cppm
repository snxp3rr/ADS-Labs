export module lu;

import std;
import matrix;

export template <typename T>
void lu_decomposition(const Matrix<T>& source, Matrix<T>& lower, Matrix<T>& upper) {
    if (source.rows() != source.cols()) {
        throw std::invalid_argument("Matrix must be square for LU decomposition");
    }

    const std::size_t n = source.rows();

    upper = source;
    lower = Matrix<T>(n, n, T{});

    for (std::size_t i = 0; i < n; ++i) {
        lower(i, i) = T(1);
    }

    for (std::size_t k = 0; k < n; ++k) {
        if (upper(k, k) == T{}) {
            throw std::runtime_error("Zero pivot encountered. LU decomposition failed.");
        }

        for (std::size_t i = k + 1; i < n; ++i) {
            const T factor = upper(i, k) / upper(k, k);
            lower(i, k) = factor;

            for (std::size_t j = k; j < n; ++j) {
                upper(i, j) = upper(i, j) - factor * upper(k, j);
            }
        }
    }
}