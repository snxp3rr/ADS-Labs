import std;
import stats;
import insertion_sort;
import shell_sort;
import merge_sort;

namespace {

using sort_function = stats (*)(std::vector<int>&);
using make_function = std::vector<int> (*)(std::size_t);

struct sorter {
    const char* name;
    sort_function sort;
};

struct data_case {
    const char* name;
    make_function make;
};

std::vector<int> make_sorted(std::size_t n) {
    std::vector<int> data(n);

    for (std::size_t i = 0; i < n; ++i) {
        data[i] = static_cast<int>(i);
    }

    return data;
}

std::vector<int> make_reversed(std::size_t n) {
    std::vector<int> data(n);

    if (n == 0) {
        return data;
    }

    for (std::size_t i = 0; i < n; ++i) {
        data[i] = static_cast<int>(n - 1 - i);
    }

    return data;
}

std::vector<int> make_random(std::size_t n, std::uint64_t seed) {
    std::vector<int> data(n);

    if (n == 0) {
        return data;
    }

    std::mt19937_64 gen(seed);
    std::uniform_int_distribution<int> dist(0, static_cast<int>(n - 1));

    for (std::size_t i = 0; i < n; ++i) {
        data[i] = dist(gen);
    }

    return data;
}

void accumulate(stats& total, const stats& part) {
    total.comparison_count += part.comparison_count;
    total.copy_count += part.copy_count;
}

void print_stats(
    const char* algorithm,
    std::size_t length,
    const char* case_name,
    const stats& s
) {
    std::cout << algorithm << ','
              << length << ','
              << case_name << ','
              << s.comparison_count << ','
              << s.copy_count << '\n';
}

void print_average(
    const char* algorithm,
    std::size_t length,
    const char* case_name,
    const stats& sum,
    std::size_t runs
) {
    const double comparisons =
        static_cast<double>(sum.comparison_count) / static_cast<double>(runs);

    const double copies =
        static_cast<double>(sum.copy_count) / static_cast<double>(runs);

    std::cout << algorithm << ','
              << length << ','
              << case_name << ','
              << comparisons << ','
              << copies << '\n';
}

}

int main() {
    try {
        std::cout << "algorithm,length,case,comparison_count,copy_count\n";

        const sorter sorters[] = {
            {"insertion", insertion_sort},
            {"shell", shell_sort},
            {"merge", natural_two_way_merge_sort}
        };

        const data_case cases[] = {
            {"sorted", make_sorted},
            {"reversed", make_reversed}
        };

        const std::size_t lengths[] = {
            1000,
            2000,
            3000,
            4000,
            5000,
            6000,
            7000,
            8000,
            9000,
            10000,
            25000,
            50000
        };

        const std::size_t average_runs = 100;
        const std::uint64_t base_seed = 123456789ULL;

        for (std::size_t n : lengths) {
            for (const sorter& sorter : sorters) {
                stats total{};

                for (std::size_t run = 0; run < average_runs; ++run) {
                    const std::uint64_t seed =
                        base_seed +
                        static_cast<std::uint64_t>(n) *
                        static_cast<std::uint64_t>(average_runs) +
                        static_cast<std::uint64_t>(run);

                    std::vector<int> data = make_random(n, seed);
                    accumulate(total, sorter.sort(data));
                }

                print_average(sorter.name, n, "average", total, average_runs);

                for (const data_case& data_case : cases) {
                    std::vector<int> data = data_case.make(n);
                    print_stats(sorter.name, n, data_case.name, sorter.sort(data));
                }
            }
        }

    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}