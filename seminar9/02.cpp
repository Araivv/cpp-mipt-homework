#include <iostream>

class Vector2f {
public:
    float x = 0.0f;
    float y = 0.0f;

    Vector2f() = default;
    Vector2f(float x, float y) : x(x), y(y) {}

    Vector2f operator+() const { return *this; }
    Vector2f operator-() const { return Vector2f(-x, -y); }

    Vector2f operator+(const Vector2f& rhs) const { return Vector2f(x + rhs.x, y + rhs.y); }
    Vector2f operator-(const Vector2f& rhs) const { return Vector2f(x - rhs.x, y - rhs.y); }
    Vector2f operator*(float s) const { return Vector2f(x * s, y * s); }
    float operator*(const Vector2f& rhs) const { return x * rhs.x + y * rhs.y; }

    Vector2f& operator+=(const Vector2f& rhs) { x += rhs.x; y += rhs.y; return *this; }
    Vector2f& operator-=(const Vector2f& rhs) { x -= rhs.x; y -= rhs.y; return *this; }
    Vector2f& operator*=(float s) { x *= s; y *= s; return *this; }
    Vector2f& operator/=(float s) { x /= s; y /= s; return *this; }

    bool operator==(const Vector2f& rhs) const { return x == rhs.x && y == rhs.y; }
    bool operator!=(const Vector2f& rhs) const { return !(*this == rhs); }
};

inline Vector2f operator*(float s, const Vector2f& v) { return v * s; }
inline std::ostream& operator<<(std::ostream& out, const Vector2f& v) { return out << "(" << v.x << ", " << v.y << ")"; }
inline std::istream& operator>>(std::istream& in, Vector2f& v) { return in >> v.x >> v.y; }

int main() {
    using std::cout, std::endl;
    Vector2f a{1.0f, 2.0f};
    Vector2f b{4.0f, -1.0f};
    cout << "a = " << a << endl << "b = " << b << endl;
    cout << "a + b = " << (a + b) << endl;
    cout << "-a = " << (-a) << endl;
    cout << "Scalar product of a and b: " << (a * b) << endl;
    a /= 5.0f;
    cout << "a after a /= 5: " << a << endl;
    a += b;
    cout << "a after a += b: " << a << endl;
    return 0;
}
