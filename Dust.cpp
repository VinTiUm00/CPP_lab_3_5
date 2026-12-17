#include "Dust.h"
#include <random>
#include <ctime>

Dust::Dust(int d_amount, Point& point, double time_life) {
    c_time = 0.0;
    time_end = c_time + time_life;
    amount = d_amount;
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
    for (const Ball& ball : balls){
        ball.draw(painter);
    }
}

void Dust::update(double timePerTick){
    if (c_time >= time_end){
        amount = 0;
        balls = std::vector<Ball>(0);
        return;
    }

    c_time += timePerTick;
    updateVelocity();
    updatePosition(timePerTick);
}

void Dust::updateVelocity(){
    for (Ball& ball : balls){
        Velocity ball_velocity = ball.getVelocity();
        float new_speed = ball_velocity.getAbs() * 0.999;
        Velocity new_velocity(new_speed, ball_velocity.getAngle());

        ball.setVelocity(new_velocity);
    }
}

void Dust::updatePosition(double timePerTick){
    for (Ball& ball : balls) {
        Point newPos =
            ball.getCenter() + ball.getVelocity().vector() * timePerTick;
        ball.setCenter(newPos);
    }
}

int Dust::getAmount(){
    return amount;
}