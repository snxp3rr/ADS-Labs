export module shell_sort;

import std;
import stats;

export stats shell_sort(std::vector<int>& data) {
    stats result;

    const std::size_t n = data.size();

    for (std::size_t gap = n / 2; gap > 0; gap /= 2) {
        for (std::size_t i = gap; i < n; ++i) {
            int temp = data[i];
            ++result.copy_count;

            std::size_t j = i;

            while (j >= gap) {
                ++result.comparison_count;

                if (!(data[j - gap] > temp)) {
                    break;
                }

                data[j] = data[j - gap];
                ++result.copy_count;

                j -= gap;
            }

            data[j] = temp;
            ++result.copy_count;
        }
    }

    return result;
}