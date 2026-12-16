#pragma once
#include "Painter.h"
#include "Point.h"
#include "Velocity.h"

class Ball {
public:
    void setVelocity(const Velocity& velocity);
    Velocity getVelocity() const;
    void draw(Painter& painter) const;
    void setCenter(const Point& center);
    Point getCenter() const;
    double getRadius() const;
    double getMass() const;
    bool getCollidable() const;
    Ball(Point center, double radius, Velocity velocity, Color color, bool collidable);
    Ball(){};
private:
    Velocity ball_velocity;
    Point ball_center;
    double ball_radius;
    Color ball_color;
    bool isCollidable;
};
