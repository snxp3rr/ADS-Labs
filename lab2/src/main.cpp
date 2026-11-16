import std;
import linked_list;
import reverse;

int main() {
    try {
        std::cout << std::boolalpha;

        std::random_device rd;

        LinkedList<int> a(5, 0, 9, rd());
        std::cout << "a: " << a << '\n';

        reverse_list(a);
        std::cout << "reversed a: " << a << '\n';

        LinkedList<int> b(3, 10, 20, rd());
        std::cout << "b: " << b << '\n';

        a.push_tail(b);
        std::cout << "a.push_tail(b): " << a << '\n';

        a.push_head(b);
        std::cout << "a.push_head(b): " << a << '\n';

        a.push_tail(100);
        a.push_head(200);
        std::cout << "after element pushes: " << a << '\n';

        a.push_tail(7);
        a.push_head(7);
        std::cout << "with duplicates: " << a << '\n';

        a.delete_node(7);
        std::cout << "after delete_node(7): " << a << '\n';

        std::cout << "pop_head: " << a.pop_head() << '\n';
        std::cout << "pop_tail: " << a.pop_tail() << '\n';
        std::cout << "after pops: " << a << '\n';

        if (!a.empty()) {
            a[0] = 42;
            std::cout << "a[0]: " << a[0] << '\n';
        }

        std::cout << "size: " << a.size() << '\n';
        std::cout << "empty: " << a.empty() << '\n';

        LinkedList<int> copy_a(a);
        LinkedList<int> assigned_a;
        assigned_a = a;

        std::cout << "copy_a: " << copy_a << '\n';
        std::cout << "assigned_a: " << assigned_a << '\n';

        LinkedList<double> d(4, 0.0, 1.0, rd());
        std::cout << "double list: " << d << '\n';

        reverse_list(d);
        std::cout << "reversed double list: " << d << '\n';

    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}