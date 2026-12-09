#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>

class Number {
private:
    int* data = nullptr;
    std::size_t size = 0;
    std::size_t capacity = 0;

    void reallocate(std::size_t new_cap) {
        if (new_cap < 1) new_cap = 1;
        int* new_data = static_cast<int*>(std::malloc(new_cap * sizeof(int)));
        std::size_t copy_n = std::min(size, new_cap);
        for (std::size_t i = 0; i < copy_n; ++i) new_data[i] = data[i];
        std::free(data);
        data = new_data;
        capacity = new_cap;
        if (size > capacity) size = capacity;
    }

    void trim() {
        while (size > 1 && data[size - 1] == 0) --size;
    }

public:
    Number() : size(1), capacity(1) {
        data = static_cast<int*>(std::malloc(capacity * sizeof(int)));
        data[0] = 0;
    }

    Number(const Number& other) : size(other.size), capacity(other.capacity) {
        data = static_cast<int*>(std::malloc(capacity * sizeof(int)));
        for (std::size_t i = 0; i < size; ++i) data[i] = other.data[i];
    }

    Number(const std::string& str) {
        size = str.empty() ? 1 : str.size();
        capacity = size;
        data = static_cast<int*>(std::malloc(capacity * sizeof(int)));
        if (str.empty()) { data[0] = 0; return; }
        for (std::size_t i = 0; i < str.size(); ++i) data[i] = str[str.size() - 1 - i] - '0';
        trim();
    }

    ~Number() { std::free(data); }

    Number& operator=(const Number& other) {
        if (this == &other) return *this;
        if (capacity < other.size) reallocate(other.size);
        size = other.size;
        for (std::size_t i = 0; i < size; ++i) data[i] = other.data[i];
        trim();
        return *this;
    }

    bool isEven() const { return (data[0] % 2) == 0; }

    Number& operator+=(const Number& rhs) {
        std::size_t max_n = std::max(size, rhs.size) + 1;
        if (capacity < max_n) reallocate(max_n);
        int carry = 0;
        std::size_t old_size = size;
        size = std::max(size, rhs.size);
        for (std::size_t i = 0; i < size; ++i) {
            int a_d = (i < old_size) ? data[i] : 0;
            int b_d = (i < rhs.size) ? rhs.data[i] : 0;
            int sum = a_d + b_d + carry;
            data[i] = sum % 10;
            carry = sum / 10;
        }
        if (carry > 0) data[size++] = carry;
        trim();
        return *this;
    }

    Number operator+(const Number& rhs) const {
        Number tmp(*this);
        tmp += rhs;
        return tmp;
    }

    Number operator*(const Number& rhs) const {
        Number res;
        std::size_t out_n = size + rhs.size;
        std::free(res.data);
        res.capacity = out_n;
        res.size = out_n;
        res.data = static_cast<int*>(std::calloc(out_n, sizeof(int)));

        for (std::size_t i = 0; i < size; ++i) {
            int carry = 0;
            for (std::size_t j = 0; j < rhs.size || carry; ++j) {
                long long cur = res.data[i + j] +
                                (j < rhs.size ? static_cast<long long>(data[i]) * rhs.data[j] : 0LL) +
                                carry;
                res.data[i + j] = static_cast<int>(cur % 10);
                carry = static_cast<int>(cur / 10);
            }
        }
        res.trim();
        return res;
    }

    friend std::ostream& operator<<(std::ostream& out, const Number& n) {
        for (std::size_t i = n.size; i > 0; --i) out << n.data[i - 1];
        return out;
    }
};

int main() {
    Number f0("0"), f1("1");
    for (int i = 2; i <= 1000; ++i) {
        Number f2 = f0 + f1;
        f0 = f1;
        f1 = f2;
    }
    std::cout << "F(1000) = " << f1 << "\n";

    Number fact("1");
    for (int i = 2; i <= 1000; ++i) fact = fact * Number(std::to_string(i));
    std::cout << "1000! = " << fact << "\n";
    return 0;
}
