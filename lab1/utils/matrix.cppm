export module matrix;

import std;

export template <typename>
struct IsComplex : std::false_type {};

export template <typename U>
struct IsComplex<std::complex<U>> : std::true_type {};

export template <typename T>
inline constexpr bool is_complex_v = IsComplex<T>::value;

export template <typename T>
class Matrix {
private:
    T* data_;
    std::size_t rows_;
    std::size_t cols_;
    [[maybe_unused]] static constexpr double kEpsilon = 1e-9;

public:
    Matrix(std::size_t rows, std::size_t cols, const T& value)
        : data_(nullptr), rows_(rows), cols_(cols) {
        if (rows == 0 || cols == 0) {
            throw std::invalid_argument("Matrix dimensions must be positive");
        }

        data_ = new T[rows * cols];
        for (std::size_t i = 0; i < rows * cols; ++i) {
            data_[i] = value;
        }
    }

    Matrix(std::size_t rows, std::size_t cols, const T& lower, const T& upper)
        : data_(nullptr), rows_(rows), cols_(cols) {
        if (rows == 0 || cols == 0) {
            throw std::invalid_argument("Matrix dimensions must be positive");
        }

        data_ = new T[rows * cols];

        std::random_device rd;
        std::mt19937 gen(rd());

        if constexpr (std::is_integral_v<T>) {
            std::uniform_int_distribution<T> dist(lower, upper);
            for (std::size_t i = 0; i < rows * cols; ++i) {
                data_[i] = dist(gen);
            }
        } else if constexpr (std::is_floating_point_v<T>) {
            std::uniform_real_distribution<T> dist(lower, upper);
            for (std::size_t i = 0; i < rows * cols; ++i) {
                data_[i] = dist(gen);
            }
        } else {
            static_assert(is_complex_v<T>, "Unsupported matrix element type");

            using real_type = typename T::value_type;
            std::uniform_real_distribution<real_type> dist(lower.real(), upper.real());

            for (std::size_t i = 0; i < rows * cols; ++i) {
                data_[i] = T(dist(gen), dist(gen));
            }
        }
    }

    ~Matrix() {
        delete[] data_;
    }

    Matrix(const Matrix& other)
        : data_(nullptr), rows_(other.rows_), cols_(other.cols_) {
        const std::size_t total = rows_ * cols_;
        data_ = new T[total];

        for (std::size_t i = 0; i < total; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            const std::size_t total = other.rows_ * other.cols_;
            T* new_data = new T[total];

            for (std::size_t i = 0; i < total; ++i) {
                new_data[i] = other.data_[i];
            }

            delete[] data_;
            data_ = new_data;
            rows_ = other.rows_;
            cols_ = other.cols_;
        }

        return *this;
    }

    T& operator()(std::size_t i, std::size_t j) {
        if (i >= rows_ || j >= cols_) {
            throw std::out_of_range("Index out of range");
        }

        return data_[i * cols_ + j];
    }

    const T& operator()(std::size_t i, std::size_t j) const {
        if (i >= rows_ || j >= cols_) {
            throw std::out_of_range("Index out of range");
        }

        return data_[i * cols_ + j];
    }

    bool operator==(const Matrix& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            return false;
        }

        const std::size_t total = rows_ * cols_;

        for (std::size_t i = 0; i < total; ++i) {
            if constexpr (std::is_floating_point_v<T> || is_complex_v<T>) {
                if (static_cast<double>(std::abs(data_[i] - other.data_[i])) > kEpsilon) {
                    return false;
                }
            } else {
                if (data_[i] != other.data_[i]) {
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
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrices must have the same size");
        }

        Matrix result(rows_, cols_, T{});
        const std::size_t total = rows_ * cols_;

        for (std::size_t i = 0; i < total; ++i) {
            result.data_[i] = data_[i] + other.data_[i];
        }

        return result;
    }

    Matrix operator-() const {
        Matrix result(rows_, cols_, T{});
        const std::size_t total = rows_ * cols_;

        for (std::size_t i = 0; i < total; ++i) {
            result.data_[i] = -data_[i];
        }

        return result;
    }

    Matrix operator-(const Matrix& other) const {
        return *this + (-other);
    }

    Matrix operator*(const Matrix& other) const {
        if (cols_ != other.rows_) {
            throw std::invalid_argument("Matrix dimensions mismatch for multiplication");
        }

        Matrix result(rows_, other.cols_, T{});

        for (std::size_t i = 0; i < rows_; ++i) {
            for (std::size_t j = 0; j < other.cols_; ++j) {
                T sum{};

                for (std::size_t k = 0; k < cols_; ++k) {
                    sum = sum + (*this)(i, k) * other(k, j);
                }

                result(i, j) = sum;
            }
        }

        return result;
    }

    Matrix operator*(const T& scalar) const {
        Matrix result(rows_, cols_, T{});
        const std::size_t total = rows_ * cols_;

        for (std::size_t i = 0; i < total; ++i) {
            result.data_[i] = data_[i] * scalar;
        }

        return result;
    }

    Matrix operator/(const T& scalar) const {
        if (scalar == T{}) {
            throw std::invalid_argument("Division by zero");
        }

        if constexpr (std::is_integral_v<T>) {
            Matrix result(rows_, cols_, T{});
            const std::size_t total = rows_ * cols_;

            for (std::size_t i = 0; i < total; ++i) {
                result.data_[i] = data_[i] / scalar;
            }

            return result;
        } else {
            return *this * (T(1) / scalar);
        }
    }

    T trace() const {
        if (rows_ != cols_) {
            throw std::invalid_argument("Trace only for square matrices");
        }

        T sum{};

        for (std::size_t i = 0; i < rows_; ++i) {
            sum = sum + (*this)(i, i);
        }

        return sum;
    }

    std::size_t rows() const {
        return rows_;
    }

    std::size_t cols() const {
        return cols_;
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
            if (j > 0) {
                os << ' ';
            }

            os << m(i, j);
        }

        os << '\n';
    }

    return os;
}