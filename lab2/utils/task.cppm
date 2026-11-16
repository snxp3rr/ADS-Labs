export module reverse;

import std;
import linked_list;

export template <typename T>
void reverse_list(LinkedList<T>& list) {
    LinkedList<T> temp;

    while (!list.empty()) {
        temp.push_head(list.pop_head());
    }

    while (!temp.empty()) {
        list.push_tail(temp.pop_head());
    }
}