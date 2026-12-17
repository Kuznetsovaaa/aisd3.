module;

#include <cstddef>

export module sorting_list;

import linked_list;
import sorting;

export stats bubble_sort(LinkedList<int> list) {
    stats result;
    const std::size_t n = list.get_size();
    if (n < 2) {
        return result;
    }

    for (std::size_t i = 0; i + 1 < n; ++i) {
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            ++result.comparison_count;
            if (list[j] > list[j + 1]) {
                int temp = list[j];
                ++result.copy_count;
                list[j] = list[j + 1];
                ++result.copy_count;
                list[j + 1] = temp;
                ++result.copy_count;
            }
        }
    }
    return result;
}