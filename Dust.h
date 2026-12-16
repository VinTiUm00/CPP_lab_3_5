#pragma once

#include "Ball.hpp"
#include <time.h>
#include <vector>

class Dust {
public:
    Dust(int d_amount, Point& point, time_t d_time_start, double time_life);
    Dust(){};
    void updateVelocity(int time);
    int getAmount();
    void drawBalls(Painter& painter);
private:
    int amount;
    std::vector<Ball> balls;
    double time_end;
    double time_start;
    void createDust(Point& point);
};