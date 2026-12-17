module;

#include <cstddef>
#include <utility>
#include <vector>

export module sorting;

export struct stats {
    std::size_t comparison_count = 0;
    std::size_t copy_count = 0;
};

export stats shell_sort(std::vector<int> values);
export stats heap_sort(std::vector<int> values);

export stats shell_sort(std::vector<int> values) {
    stats result;
    const std::size_t n = values.size();
    if (n < 2) {
        return result;
    }

    for (std::size_t gap = n / 2; gap > 0; gap /= 2) {
        for (std::size_t i = gap; i < n; ++i) {
            int temp = values[i];
            ++result.copy_count;

            std::size_t j = i;
            while (j >= gap) {
                ++result.comparison_count;
                if (values[j - gap] > temp) {
                    values[j] = values[j - gap];
                    ++result.copy_count;
                    j -= gap;
                }
                else {
                    break;
                }
            }
            values[j] = temp;
            ++result.copy_count;
        }
    }
    return result;
}

export void heap_sift_down(std::vector<int>& values, std::size_t root, std::size_t end, stats& result) {
    std::size_t child = 2 * root + 1;
    while (child < end) {
        ++result.comparison_count;
        if (child + 1 < end && values[child] < values[child + 1]) {
            ++child;
        }
        ++result.comparison_count;
        if (values[root] < values[child]) {
            std::swap(values[root], values[child]);
            result.copy_count += 3;
            root = child;
            child = 2 * root + 1;
        }
        else {
            break;
        }
    }
}

export stats heap_sort(std::vector<int> values) {
    stats result;
    const std::size_t n = values.size();
    if (n < 2) {
        return result;
    }

    for (std::size_t i = n / 2; i-- > 0;) {
        heap_sift_down(values, i, n, result);
    }

    for (std::size_t end = n - 1; end > 0; --end) {
        std::swap(values[0], values[end]);
        result.copy_count += 3;
        heap_sift_down(values, 0, end, result);
    }
    return result;
}