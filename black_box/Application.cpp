#include "Application.h"
#include "../World.h"
#include <SFML/Window/Event.hpp>
#include <chrono>
#include <map>
#include <future>

Application::Application(const char* name)
    : window{{1280u, 960u},
             name,
             sf::Style::Titlebar | sf::Style::Close,
             sf::ContextSettings(0, 0, 4)},
      view({0., 0.}, 1280, 960, 0.2) {}

void Application::run(World& world) {
    time = std::chrono::system_clock::now();
    totalTime = 0.;

    while (window.isOpen()) {
        processEvents();
        updateWorld(world);
        drawWorld(world);
    }
}

void Application::processEvents() {
    for (sf::Event event{}; window.pollEvent(event); /**/) {
        if (event.type == sf::Event::EventType::Closed) {
            window.close();
        } else if (event.type == sf::Event::EventType::MouseWheelScrolled) {
            view.onZoom(event.mouseWheelScroll.delta);
        }
    }
}

void Application::updateWorld(World& world) {
    const auto currentTime = std::chrono::system_clock::now();
    const double delta =
        std::chrono::duration_cast<std::chrono::duration<double>>(currentTime -
                                                                  time)
            .count();
    time = currentTime;

    totalTime += delta;

    if (totalTime < 10.) {
        world.update(delta);
    }
    else if (!dustCleared) {
        dustCleared = true;
        // асинхронно убираем все частицы после конца симуляции
        auto cleanup = std::async(std::launch::async, [&world]() {
            world.clearDust();
        });
        cleanup.wait(); // ждём до drawWorld
    }
}

void Application::drawWorld(const World& world) {
    Painter painter(window, view);
    world.show(painter);
}
