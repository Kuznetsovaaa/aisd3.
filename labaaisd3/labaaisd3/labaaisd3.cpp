#include <iostream>

import sorting;
import sorting_list;
import linked_list;
import experiments;

int main() {
    std::vector<int> a = { 5, 2, 9, 1, 5, 6 };

    stats s1 = shell_sort(a);
    std::cout << "Shell sort: comparisons = " << s1.comparison_count
        << ", copies = " << s1.copy_count << "\n";

    stats s2 = heap_sort(a);
    std::cout << "Heap sort: comparisons = " << s2.comparison_count
        << ", copies = " << s2.copy_count << "\n";

    LinkedList<int> list;
    for (int x : a) {
        list.push_tail(x);
    }
    stats s3 = bubble_sort(list);
    std::cout << "Bubble sort (list): comparisons = " << s3.comparison_count
        << ", copies = " << s3.copy_count << "\n";

    std::cout << "\nRunning experiments...\n";
    run_experiments();

    return 0;
}