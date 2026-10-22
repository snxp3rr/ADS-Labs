export module matrix;

import std;

template <typename>
struct IsComplex : std::false_type {};

template <typename U>
struct IsComplex<std::complex<U>> : std::true_type {};

template <typename T>
inline constexpr bool is_complex_v = IsComplex<T>::value;

export template <typename T>
class Matrix {
    T* data = nullptr;
    std::size_t row_count = 0;
    std::size_t col_count = 0;
    static constexpr double epsilon = 1e-9;

    std::size_t size() const {
        return row_count * col_count;
    }

    void allocate(std::size_t rows, std::size_t cols) {
        if (rows == 0 || cols == 0) {
            throw std::invalid_argument("Matrix dimensions must be positive");
        }
        row_count = rows;
        col_count = cols;
        data = new T[rows * cols];
    }

    template <typename F>
    Matrix map(F f) const {
        Matrix result(row_count, col_count, T{});
        for (std::size_t i = 0; i < size(); ++i) {
            result.data[i] = f(data[i]);
        }
        return result;
    }

    template <typename F>
    Matrix zip(const Matrix& other, F f) const {
        if (row_count != other.row_count || col_count != other.col_count) {
            throw std::invalid_argument("Matrices must have the same size");
        }
        Matrix result(row_count, col_count, T{});
        for (std::size_t i = 0; i < size(); ++i) {
            result.data[i] = f(data[i], other.data[i]);
        }
        return result;
    }

public:
    Matrix(std::size_t rows, std::size_t cols, const T& value) {
        allocate(rows, cols);
        for (std::size_t i = 0; i < size(); ++i) {
            data[i] = value;
        }
    }

    Matrix(std::size_t rows, std::size_t cols, const T& lower, const T& upper) {
        allocate(rows, cols);

        std::random_device rd;
        std::mt19937 gen(rd());

        if constexpr (std::is_integral_v<T>) {
            std::uniform_int_distribution<T> dist(lower, upper);
            for (std::size_t i = 0; i < size(); ++i) {
                data[i] = dist(gen);
            }
        } else if constexpr (std::is_floating_point_v<T>) {
            std::uniform_real_distribution<T> dist(lower, upper);
            for (std::size_t i = 0; i < size(); ++i) {
                data[i] = dist(gen);
            }
        } else {
            static_assert(is_complex_v<T>, "Unsupported element type");

            using RealType = typename T::value_type;
            std::uniform_real_distribution<RealType> dist(lower.real(), upper.real());

            for (std::size_t i = 0; i < size(); ++i) {
                data[i] = T(dist(gen), dist(gen));
            }
        }
    }

    ~Matrix() {
        delete[] data;
    }

    Matrix(const Matrix& other)
        : row_count(other.row_count), col_count(other.col_count) {
        data = new T[size()];
        for (std::size_t i = 0; i < size(); ++i) {
            data[i] = other.data[i];
        }
    }

    friend void swap(Matrix& a, Matrix& b) noexcept {
        std::swap(a.data, b.data);
        std::swap(a.row_count, b.row_count);
        std::swap(a.col_count, b.col_count);
    }

    Matrix& operator=(Matrix other) noexcept {
        swap(*this, other);
        return *this;
    }

    T& operator()(std::size_t i, std::size_t j) {
        if (i >= row_count || j >= col_count) {
            throw std::out_of_range("Index out of range");
        }
        return data[i * col_count + j];
    }

    const T& operator()(std::size_t i, std::size_t j) const {
        if (i >= row_count || j >= col_count) {
            throw std::out_of_range("Index out of range");
        }
        return data[i * col_count + j];
    }

    bool operator==(const Matrix& other) const {
        if (row_count != other.row_count || col_count != other.col_count) {
            return false;
        }

        for (std::size_t i = 0; i < size(); ++i) {
            if constexpr (std::is_floating_point_v<T> || is_complex_v<T>) {
                if (std::abs(data[i] - other.data[i]) > epsilon) {
                    return false;
                }
            } else {
                if (data[i] != other.data[i]) {
                    return false;
                }
            }
        }

        return true;
    }

    bool operator!=(const Matrix& other) const {
        return !(*this == other);
    }

    Matrix operator+(const Matrix& other) const {
        return zip(other, [](T a, T b) {
            return a + b;
        });
    }

    Matrix operator-() const {
        return map([](T a) {
            return -a;
        });
    }

    Matrix operator-(const Matrix& other) const {
        return *this + (-other);
    }

    Matrix operator*(const Matrix& other) const {
        if (col_count != other.row_count) {
            throw std::invalid_argument("Matrix dimensions mismatch for multiplication");
        }

        Matrix result(row_count, other.col_count, T{});

        for (std::size_t i = 0; i < row_count; ++i) {
            for (std::size_t j = 0; j < other.col_count; ++j) {
                T sum{};
                for (std::size_t k = 0; k < col_count; ++k) {
                    sum += (*this)(i, k) * other(k, j);
                }
                result(i, j) = sum;
            }
        }

        return result;
    }

    Matrix operator*(const T& scalar) const {
        return map([scalar](T a) {
            return a * scalar;
        });
    }

    Matrix operator/(const T& scalar) const {
        if (scalar == T{}) {
            throw std::invalid_argument("Division by zero");
        }

        if constexpr (std::is_integral_v<T>) {
            return map([scalar](T a) {
                return a / scalar;
            });
        } else {
            return *this * (T(1) / scalar);
        }
    }

    T trace() const {
        if (row_count != col_count) {
            throw std::invalid_argument("Trace only for square matrices");
        }

        T sum{};
        for (std::size_t i = 0; i < row_count; ++i) {
            sum += (*this)(i, i);
        }
        return sum;
    }

    std::size_t rows() const {
        return row_count;
    }

    std::size_t cols() const {
        return col_count;
    }
};

export template <typename T>
Matrix<T> operator*(const T& scalar, const Matrix<T>& m) {
    return m * scalar;
}

export template <typename T>
std::ostream& operator<<(std::ostream& os, const Matrix<T>& m) {
    for (std::size_t i = 0; i < m.rows(); ++i) {
        for (std::size_t j = 0; j < m.cols(); ++j) {
            os << m(i, j) << ' ';
        }
        os << '\n';
    }
    return os;
}