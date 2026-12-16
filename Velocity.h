#pragma once
#include "Point.h"
#include <cmath>

class Velocity {
  public:
    inline Velocity() = default;

    // TODO: комментарии
    inline Velocity(double abs, double angle) {
        const double x = std::cos(angle);
        const double y = std::sin(angle);
        vec = Point{x, y} * abs;

        v_abs = abs;
        v_angle = angle;
    }

    inline Velocity(const Point& vector) {
        setVector(vector);
    }

    inline void setVector(const Point& vector) {
        vec = vector;
    }

    inline Point vector() const {
        return vec;
    }

    // Перегрузка
    friend std::istream& operator>>(std::istream& stream, Velocity& velocity) {
        Point point;
        stream >> point.x >> point.y;
        velocity.vec = point;
        return stream;
    }

    double getAbs(){
        return v_abs;
    }

    double getAngle(){
        return v_angle;
    }
    
  private:
    Point vec;
    double v_abs;
    double v_angle;
};
