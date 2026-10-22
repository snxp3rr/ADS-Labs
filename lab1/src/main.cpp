import std;
import matrix;
import lu;

template <typename T>
void demonstrate(const T& lower, const T& upper) {
    Matrix<T> a(2, 2, lower, upper);
    Matrix<T> b(2, 2, T(2));

    std::cout << "a:\n" << a;
    std::cout << "b:\n" << b;

    std::cout << "a + b:\n" << (a + b);
    std::cout << "a - b:\n" << (a - b);
    std::cout << "-a:\n" << (-a);

    std::cout << "a * b:\n" << (a * b);
    std::cout << "a * T(2):\n" << (a * T(2));
    std::cout << "T(2) * a:\n" << (T(2) * a);
    std::cout << "a / T(2):\n" << (a / T(2));

    std::cout << "trace: " << a.trace() << '\n';

    a(0, 0) = T(9);
    std::cout << "a(0, 0): " << a(0, 0) << '\n';

    std::cout << "a == a: " << (a == a) << '\n';
    std::cout << "a != b: " << (a != b) << '\n';
}

int main() {
    try {
        std::cout << std::boolalpha;

        demonstrate<int>(0, 9);
        demonstrate<float>(0.0f, 1.0f);
        demonstrate<double>(0.0, 1.0);

        using ComplexFloat = std::complex<float>;
        using ComplexDouble = std::complex<double>;

        demonstrate<ComplexFloat>(
            ComplexFloat(0.0f, 0.0f),
            ComplexFloat(1.0f, 1.0f)
        );

        demonstrate<ComplexDouble>(
            ComplexDouble(0.0, 0.0),
            ComplexDouble(1.0, 1.0)
        );

        Matrix<double> source(2, 2, 0.0);
        source(0, 0) = 4.0;
        source(0, 1) = 3.0;
        source(1, 0) = 2.0;
        source(1, 1) = 1.0;

        Matrix<double> lower(2, 2, 0.0);
        Matrix<double> upper(2, 2, 0.0);

        lu_decomposition(source, lower, upper);

        std::cout << "source:\n" << source;
        std::cout << "lower:\n" << lower;
        std::cout << "upper:\n" << upper;
        std::cout << "lower * upper:\n" << (lower * upper);
        std::cout << "source == lower * upper: " << (source == (lower * upper)) << '\n';

    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}