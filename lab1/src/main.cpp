import std;
import matrix;
import lu;

int main() {
    try {
        std::cout << std::boolalpha;

        Matrix<int> mi(2, 2, 1, 9);
        Matrix<int> fi(2, 2, 2);

        std::cout << "Matrix<int> random:\n" << mi << "\n";
        std::cout << "Matrix<int> fill:\n" << fi << "\n";

        std::cout << "mi + fi:\n" << (mi + fi) << "\n";
        std::cout << "mi - fi:\n" << (mi - fi) << "\n";
        std::cout << "-mi:\n" << (-mi) << "\n";
        std::cout << "mi * fi:\n" << (mi * fi) << "\n";
        std::cout << "mi * 2:\n" << (mi * 2) << "\n";
        std::cout << "2 * mi:\n" << (2 * mi) << "\n";
        std::cout << "mi / 2:\n" << (mi / 2) << "\n";

        std::cout << "trace(mi): " << mi.trace() << "\n";

        std::cout << "mi(0, 1) before write: " << mi(0, 1) << "\n";
        mi(0, 1) = 42;
        std::cout << "mi(0, 1) after write: " << mi(0, 1) << "\n";

        std::cout << "mi == mi: " << (mi == mi) << "\n";
        std::cout << "mi != fi: " << (mi != fi) << "\n";

        Matrix<float> mf(2, 2, 1.0f, 5.0f);
        Matrix<float> ff(2, 2, 2.0f);

        std::cout << "\nMatrix<float> random:\n" << mf << "\n";
        std::cout << "mf + ff:\n" << (mf + ff) << "\n";
        std::cout << "mf - ff:\n" << (mf - ff) << "\n";
        std::cout << "mf * 2.0f:\n" << (mf * 2.0f) << "\n";
        std::cout << "mf / 2.0f:\n" << (mf / 2.0f) << "\n";
        std::cout << "trace(mf): " << mf.trace() << "\n";
        std::cout << "mf == mf: " << (mf == mf) << "\n";

        Matrix<double> md(2, 2, 1.0, 5.0);
        Matrix<double> fd(2, 2, 2.0);

        std::cout << "\nMatrix<double> random:\n" << md << "\n";
        std::cout << "md * fd:\n" << (md * fd) << "\n";
        std::cout << "md / 2.0:\n" << (md / 2.0) << "\n";
        std::cout << "trace(md): " << md.trace() << "\n";
        std::cout << "md != fd: " << (md != fd) << "\n";

        using ComplexFloat = std::complex<float>;
        using ComplexDouble = std::complex<double>;

        Matrix<ComplexFloat> mcf(
            2,
            2,
            ComplexFloat(0.0f, 0.0f),
            ComplexFloat(2.0f, 2.0f)
        );

        std::cout << "\nMatrix<complex<float>> random:\n" << mcf << "\n";
        std::cout << "mcf * ComplexFloat(2.0f, 0.0f):\n"
                  << (mcf * ComplexFloat(2.0f, 0.0f)) << "\n";
        std::cout << "trace(mcf): " << mcf.trace() << "\n";

        Matrix<ComplexDouble> mcd(
            2,
            2,
            ComplexDouble(0.0, 0.0),
            ComplexDouble(3.0, 3.0)
        );

        Matrix<ComplexDouble> fcd(2, 2, ComplexDouble(1.0, 0.0));

        std::cout << "\nMatrix<complex<double>> random:\n" << mcd << "\n";
        std::cout << "mcd + fcd:\n" << (mcd + fcd) << "\n";
        std::cout << "mcd - fcd:\n" << (mcd - fcd) << "\n";
        std::cout << "mcd * ComplexDouble(2.0, 0.0):\n"
                  << (mcd * ComplexDouble(2.0, 0.0)) << "\n";
        std::cout << "ComplexDouble(2.0, 0.0) * mcd:\n"
                  << (ComplexDouble(2.0, 0.0) * mcd) << "\n";
        std::cout << "mcd / ComplexDouble(2.0, 0.0):\n"
                  << (mcd / ComplexDouble(2.0, 0.0)) << "\n";
        std::cout << "trace(mcd): " << mcd.trace() << "\n";
        std::cout << "mcd == mcd: " << (mcd == mcd) << "\n";

        Matrix<double> A(3, 3, 0.0);

        A(0, 0) = 2.0;
        A(0, 1) = 3.0;
        A(0, 2) = 4.0;

        A(1, 0) = 6.0;
        A(1, 1) = 8.0;
        A(1, 2) = 10.0;

        A(2, 0) = 4.0;
        A(2, 1) = 10.0;
        A(2, 2) = 16.0;

        Matrix<double> L(3, 3, 0.0);
        Matrix<double> U(3, 3, 0.0);

        luDecomposition(A, L, U);

        std::cout << "\nLU decomposition input matrix A:\n" << A << "\n";
        std::cout << "L:\n" << L << "\n";
        std::cout << "U:\n" << U << "\n";
        std::cout << "L * U:\n" << (L * U) << "\n";
        std::cout << "A == L * U: " << (A == L * U) << "\n";

    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}