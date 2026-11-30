#pragma once
#include <SFML/Graphics.hpp>
#include <cstddef>
#include <string>

#include "Simulation.hpp"

class App {
    Simulation sim;
    sf::RenderWindow window;
    sf::Font font;
    std::string lookupText;
    // First visible row in the scrollable name-match panel.
    std::size_t nameResultOffset = 0;

    // Draw one frame: tick bar, B-Tree viewer, lobby, doctors, and lookup.
    void draw();

public:
    // Create the window, load the font and CSV data; throws if the font is missing.
    App();

    // Run the window loop (input, then draw) until the window is closed.
    void run();
};
