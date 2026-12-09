#include "integer.hpp"
#include <algorithm>

Integer::Integer() : digits(1, 0) {}

Integer::Integer(const std::string& str) {
    if (str.empty()) { digits = {0}; return; }
    digits.resize(str.size());
    for (std::size_t i = 0; i < str.size(); ++i) digits[i] = str[str.size() - 1 - i] - '0';
    trim();
}

void Integer::trim() {
    while (digits.size() > 1 && digits.back() == 0) digits.pop_back();
}

bool Integer::isEven() const { return (digits.front() % 2) == 0; }

Integer& Integer::operator+=(const Integer& rhs) {
    std::size_t n = std::max(digits.size(), rhs.digits.size());
    digits.resize(n, 0);
    int carry = 0;
    for (std::size_t i = 0; i < n; ++i) {
        int b_d = (i < rhs.digits.size()) ? rhs.digits[i] : 0;
        int sum = digits[i] + b_d + carry;
        digits[i] = sum % 10;
        carry = sum / 10;
    }
    if (carry > 0) digits.push_back(carry);
    trim();
    return *this;
}

Integer Integer::operator+(const Integer& rhs) const {
    Integer tmp(*this);
    tmp += rhs;
    return tmp;
}

Integer Integer::operator*(const Integer& rhs) const {
    Integer res;
    res.digits.assign(digits.size() + rhs.digits.size(), 0);
    for (std::size_t i = 0; i < digits.size(); ++i) {
        int carry = 0;
        for (std::size_t j = 0; j < rhs.digits.size() || carry; ++j) {
            long long cur = res.digits[i + j] +
                            (j < rhs.digits.size() ? static_cast<long long>(digits[i]) * rhs.digits[j] : 0LL) +
                            carry;
            res.digits[i + j] = static_cast<int>(cur % 10);
            carry = static_cast<int>(cur / 10);
        }
    }
    res.trim();
    return res;
}

std::ostream& operator<<(std::ostream& out, const Integer& n) {
    for (std::size_t i = n.digits.size(); i > 0; --i) out << n.digits[i - 1];
    return out;
}
