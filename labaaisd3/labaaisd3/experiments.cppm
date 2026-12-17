module;

#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

export module experiments;

import sorting;
import sorting_list;
import linked_list;

export void run_experiments() {
    const std::vector<std::size_t> sizes = {
        1000, 2000, 3000, 4000, 5000,
        6000, 7000, 8000, 9000, 10000,
        25000, 50000
    };

    std::mt19937 gen(12345);
    std::uniform_int_distribution<int> dist(-1000000, 1000000);

    std::cout << "\n=== SHELL SORT ===\n";
    std::cout << std::setw(8) << "n"
        << std::setw(14) << "cmp_avg"
        << std::setw(14) << "cpy_avg"
        << std::setw(14) << "cmp_sorted"
        << std::setw(14) << "cpy_sorted"
        << std::setw(14) << "cmp_rev"
        << std::setw(14) << "cpy_rev" << "\n";

    for (std::size_t n : sizes) {
        double cmp_avg = 0.0, cpy_avg = 0.0;
        for (int trial = 0; trial < 100; ++trial) {
            std::vector<int> v(n);
            for (std::size_t i = 0; i < n; ++i) v[i] = dist(gen);
            stats s = shell_sort(v);
            cmp_avg += static_cast<double>(s.comparison_count);
            cpy_avg += static_cast<double>(s.copy_count);
        }
        cmp_avg /= 100.0;
        cpy_avg /= 100.0;

        std::vector<int> sorted(n);
        for (std::size_t i = 0; i < n; ++i) sorted[i] = static_cast<int>(i);
        stats s_sorted = shell_sort(sorted);

        std::vector<int> reversed(n);
        for (std::size_t i = 0; i < n; ++i) reversed[i] = static_cast<int>(n - i);
        stats s_rev = shell_sort(reversed);

        std::cout << std::setw(8) << n
            << std::setw(14) << cmp_avg
            << std::setw(14) << cpy_avg
            << std::setw(14) << s_sorted.comparison_count
            << std::setw(14) << s_sorted.copy_count
            << std::setw(14) << s_rev.comparison_count
            << std::setw(14) << s_rev.copy_count << "\n";
    }

    std::cout << "\n=== HEAP SORT ===\n";
    std::cout << std::setw(8) << "n"
        << std::setw(14) << "cmp_avg"
        << std::setw(14) << "cpy_avg"
        << std::setw(14) << "cmp_sorted"
        << std::setw(14) << "cpy_sorted"
        << std::setw(14) << "cmp_rev"
        << std::setw(14) << "cpy_rev" << "\n";

    for (std::size_t n : sizes) {
        double cmp_avg = 0.0, cpy_avg = 0.0;
        for (int trial = 0; trial < 100; ++trial) {
            std::vector<int> v(n);
            for (std::size_t i = 0; i < n; ++i) v[i] = dist(gen);
            stats s = heap_sort(v);
            cmp_avg += static_cast<double>(s.comparison_count);
            cpy_avg += static_cast<double>(s.copy_count);
        }
        cmp_avg /= 100.0;
        cpy_avg /= 100.0;

        std::vector<int> sorted(n);
        for (std::size_t i = 0; i < n; ++i) sorted[i] = static_cast<int>(i);
        stats s_sorted = heap_sort(sorted);

        std::vector<int> reversed(n);
        for (std::size_t i = 0; i < n; ++i) reversed[i] = static_cast<int>(n - i);
        stats s_rev = heap_sort(reversed);

        std::cout << std::setw(8) << n
            << std::setw(14) << cmp_avg
            << std::setw(14) << cpy_avg
            << std::setw(14) << s_sorted.comparison_count
            << std::setw(14) << s_sorted.copy_count
            << std::setw(14) << s_rev.comparison_count
            << std::setw(14) << s_rev.copy_count << "\n";
    }

    std::cout << "\n=== BUBBLE SORT (list, n <= 3000) ===\n";
    std::cout << std::setw(8) << "n"
        << std::setw(14) << "cmp_avg"
        << std::setw(14) << "cpy_avg"
        << std::setw(14) << "cmp_sorted"
        << std::setw(14) << "cpy_sorted"
        << std::setw(14) << "cmp_rev"
        << std::setw(14) << "cpy_rev" << "\n";

    const std::vector<std::size_t> bubble_sizes = { 1000, 2000, 3000 };
    for (std::size_t n : bubble_sizes) {
        double cmp_avg = 0.0, cpy_avg = 0.0;
        for (int trial = 0; trial < 100; ++trial) {
            LinkedList<int> list;
            for (std::size_t i = 0; i < n; ++i) list.push_tail(dist(gen));
            stats s = bubble_sort(list);
            cmp_avg += static_cast<double>(s.comparison_count);
            cpy_avg += static_cast<double>(s.copy_count);
        }
        cmp_avg /= 100.0;
        cpy_avg /= 100.0;

        LinkedList<int> sorted_list;
        for (std::size_t i = 0; i < n; ++i) sorted_list.push_tail(static_cast<int>(i));
        stats s_sorted = bubble_sort(sorted_list);

        LinkedList<int> reversed_list;
        for (std::size_t i = 0; i < n; ++i) reversed_list.push_tail(static_cast<int>(n - i));
        stats s_rev = bubble_sort(reversed_list);

        std::cout << std::setw(8) << n
            << std::setw(14) << cmp_avg
            << std::setw(14) << cpy_avg
            << std::setw(14) << s_sorted.comparison_count
            << std::setw(14) << s_sorted.copy_count
            << std::setw(14) << s_rev.comparison_count
            << std::setw(14) << s_rev.copy_count << "\n";
    }
}