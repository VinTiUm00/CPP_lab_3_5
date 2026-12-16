#include "Dust.h"
#include <random>
#include <ctime>

Dust::Dust(int d_amount, Point& point, time_t d_time_start, double time_life) {
    amount = d_amount;
    time_start = d_time_start;
    time_end = d_time_start + time_life;
    createDust(point);
}

void Dust::createDust(Point& point){
    std::srand(std::time(NULL));
    for (int i = 0; i < amount; i++){
        Velocity velocity((800 + rand() % 100) / 1.0, rand() % int (2 * M_PI * pow(10, 10)) / 1.0);
        Color color(0, 0, 0);
        balls.push_back(Ball(point, 20.0, velocity, color, false));
    }
}

void Dust::drawBalls(Painter& painter){
    for (Ball ball : balls){
        ball.draw(painter);
    }
}

void Dust::updateVelocity(int c_time){
    for (Ball ball : balls){
        if (c_time >= time_end){
            amount = 0;
            balls = std::vector<Ball>(0);
            return;
        }

        Velocity ball_velocity = ball.getVelocity();
        float new_speed = ball_velocity.getAbs() * (c_time / time_end);
        Velocity new_velocity(new_speed, ball_velocity.getAngle());

        ball.setVelocity(new_velocity);
    }
}

int Dust::getAmount(){
    return amount;
}