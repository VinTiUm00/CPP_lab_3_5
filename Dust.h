#pragma once

#include "Ball.hpp"
#include <time.h>
#include <vector>

class Dust {
public:
    Dust(int d_amount, Point& point, double time_life);
    Dust(){};
    void update(double timePerTick);
    void updateVelocity();
    void updatePosition(double timePerTick);
    int getAmount();
    void drawBalls(Painter& painter);
private:
    int amount;
    std::vector<Ball> balls;
    double time_end;
    double c_time;
    void createDust(Point& point);
};