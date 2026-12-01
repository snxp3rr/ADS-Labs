export module stats;

import std;

export struct stats {
    std::size_t comparison_count = 0;
    std::size_t copy_count = 0;
};