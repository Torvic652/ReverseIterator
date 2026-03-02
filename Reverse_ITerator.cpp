#include <iostream>
#include <vector>

using namespace std;

template <typename T>
class vec {
private:
    vector<T> data;

public:
    // Add elements to the vector
    void push_back(const T& value) {
        data.push_back(value);
    }

    // Reverse iterator subclass
    class reverse_iterator {
    private:
        typename vector<T>::iterator it;

    public:
        // Constructor
        reverse_iterator(typename vector<T>::iterator iter) : it(iter) {}

        // Dereference operator
        T& operator*() {
            auto temp = it;
            return *(--temp);
        }

        // Subscript operator
        T& operator[](int index) {
            return *(*this + index);
        }

        // Addition operator
        reverse_iterator operator+(int n) const {
            return reverse_iterator(it - n);
        }

        // Prefix increment
        reverse_iterator& operator++() {
            --it;
            return *this;
        }

        // Postfix increment
        reverse_iterator operator++(int) {
            reverse_iterator temp = *this;
            --it;
            return temp;
        }

        // Subtraction operator
        reverse_iterator operator-(int n) const {
            return reverse_iterator(it + n);
        }

        // Prefix decrement
        reverse_iterator& operator--() {
            ++it;
            return *this;
        }

        // Postfix decrement
        reverse_iterator operator--(int) {
            reverse_iterator temp = *this;
            ++it;
            return temp;
        }

        // Equality operator
        bool operator==(const reverse_iterator& other) const {
            return it == other.it;
        }

        // Inequality operator
        bool operator!=(const reverse_iterator& other) const {
            return it != other.it;
        }
    };

    // rbegin function
    reverse_iterator rbegin() {
        return reverse_iterator(data.end());
    }

    // rend function
    reverse_iterator rend() {
        return reverse_iterator(data.begin());
    }
};

int main() {
    vec<int> v;
    for (int i = 1; i <= 10; ++i) {
        v.push_back(i);
    }

    cout << "Reverse iteration using reverse_iterator:\n";
    for (auto it = v.rbegin(); it != v.rend(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    return 0;
}