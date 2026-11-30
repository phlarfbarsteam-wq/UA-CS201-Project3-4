#pragma once
#include <SFML/Graphics.hpp>
#include <string>

#include "Simulation.hpp"

class App {
    Simulation sim;
    sf::RenderWindow window;
    sf::Font font;
    std::string lookupText;

    // Draw one frame: tick bar, lobby, doctors, and lookup.
    void draw();

public:
    // Create the window, load the font and CSV data; throws if the font is missing.
    App();

    // Run the window loop (input, then draw) until the window is closed.
    void run();
};
