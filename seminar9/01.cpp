#include <cmath>
#include <iostream>

struct Point {
    float x = 0.0f;
    float y = 0.0f;
};

class Circle {
private:
    Point center;
    float radius;

public:
    Circle() : center{0.0f, 0.0f}, radius(1.0f) {}
    Circle(const Point& center, float radius) : center(center) { setRadius(radius); }
    Circle(const Circle& other) : center(other.center), radius(other.radius) {}

    Point getCenter() const { return center; }
    float getRadius() const { return radius; }
    void setCenter(const Point& c) { center = c; }
    void setRadius(float r) { radius = (r < 0.0f) ? 0.0f : r; }

    float area() const { return 3.1415f * radius * radius; }

    float distance(const Point& p) const {
        float d = std::hypot(p.x - center.x, p.y - center.y) - radius;
        return (d < 0.0f) ? 0.0f : d;
    }

    bool isColliding(const Circle& c) const {
        return std::hypot(c.center.x - center.x, c.center.y - center.y) <= (radius + c.radius);
    }

    void move(const Point& p) {
        center.x += p.x;
        center.y += p.y;
    }
};

int main() {
    Circle c1;
    Circle c2({3.0f, 4.0f}, 2.0f);
    std::cout << c1.area() << " " << c2.distance({0.0f, 0.0f}) << " " << c1.isColliding(c2) << "\n";
    c1.move({1.0f, 1.0f});
    return 0;
}
