export module insertion_sort;

import std;
import stats;
import linked_list;

export stats insertion_sort(std::vector<int>& data) {
    stats result;

    const std::size_t n = data.size();

    if (n < 2) {
        return result;
    }

    linked_list<int> list;

    for (const int& value : data) {
        list.push_tail(value);
        ++result.copy_count;
    }

    node<int>* current = list.head()->next;

    while (current != nullptr) {
        node<int>* next = current->next;

        int key = current->value;
        ++result.copy_count;

        node<int>* prev = current->prev;

        while (prev != nullptr) {
            ++result.comparison_count;

            if (!(prev->value > key)) {
                break;
            }

            current->value = prev->value;
            ++result.copy_count;

            current = prev;
            prev = prev->prev;
        }

        current->value = key;
        ++result.copy_count;

        current = next;
    }

    std::size_t index = 0;

    for (node<int>* cur = list.head(); cur != nullptr; cur = cur->next) {
        data[index] = cur->value;
        ++result.copy_count;
        ++index;
    }

    return result;
}