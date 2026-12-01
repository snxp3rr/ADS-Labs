export module merge_sort;

import std;
import stats;

namespace {

struct run {
    std::size_t begin;
    std::size_t end;
};

}

export stats natural_two_way_merge_sort(std::vector<int>& data) {
    stats result;

    const std::size_t n = data.size();

    if (n < 2) {
        return result;
    }

    std::vector<run> runs;
    runs.reserve(n);

    std::size_t begin = 0;

    while (begin < n) {
        std::size_t end = begin + 1;

        while (end < n) {
            ++result.comparison_count;

            if (!(data[end - 1] <= data[end])) {
                break;
            }

            ++end;
        }

        runs.push_back(run{begin, end});
        begin = end;
    }

    std::vector<int> buffer(n);

    while (runs.size() > 1) {
        std::vector<run> next_runs;
        next_runs.reserve(runs.size());

        for (std::size_t i = 0; i < runs.size(); i += 2) {
            if (i + 1 == runs.size()) {
                next_runs.push_back(runs[i]);
                continue;
            }

            const run left = runs[i];
            const run right = runs[i + 1];

            const std::size_t l = left.begin;
            const std::size_t m = left.end;
            const std::size_t r = right.end;

            std::size_t li = l;
            std::size_t ri = m;
            std::size_t bi = l;

            while (li < m && ri < r) {
                ++result.comparison_count;

                if (data[li] <= data[ri]) {
                    buffer[bi] = data[li];
                    ++result.copy_count;
                    ++li;
                } else {
                    buffer[bi] = data[ri];
                    ++result.copy_count;
                    ++ri;
                }

                ++bi;
            }

            while (li < m) {
                buffer[bi] = data[li];
                ++result.copy_count;
                ++li;
                ++bi;
            }

            while (ri < r) {
                buffer[bi] = data[ri];
                ++result.copy_count;
                ++ri;
                ++bi;
            }

            for (std::size_t k = l; k < r; ++k) {
                data[k] = buffer[k];
                ++result.copy_count;
            }

            next_runs.push_back(run{l, r});
        }

        runs = next_runs;
    }

    return result;
}