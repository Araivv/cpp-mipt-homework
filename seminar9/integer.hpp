#ifndef INTEGER_HPP
#define INTEGER_HPP

#include <iostream>
#include <string>
#include <vector>

class Integer {
private:
    std::vector<int> digits;
    void trim();

public:
    Integer();
    Integer(const Integer& other) = default;
    explicit Integer(const std::string& str);
    Integer& operator=(const Integer& other) = default;

    bool isEven() const;
    Integer& operator+=(const Integer& rhs);
    Integer operator+(const Integer& rhs) const;
    Integer operator*(const Integer& rhs) const;

    friend std::ostream& operator<<(std::ostream& out, const Integer& n);
};

#endif
