#pragma once

#include "OpticsPhysics.h"

#include <SFML/Graphics.hpp>
#include <string>

class OpticsGraphics {
public:
    OpticsGraphics();
    void run();

private:
    void processEvents();
    void updateImages();
    void drawFrame();
    void drawRayDiagram();

    void drawPanel(
        const sf::Texture& texture,
        float x,
        float y,
        const std::string& title
    );

    void tryLoadFont();

    sf::RenderWindow window;
    sf::Font font;
    bool hasFont = false;

    double thickness;
    double refractiveIndex;
    double cameraY;
    double cameraDistance;
    double objectDistance;
    double selectedAngleDegrees;

    sf::Texture originalTexture;
    sf::Texture refractedTexture;

    sf::Image originalImage;
    sf::Image refractedImage;

    bool imagesDirty = true;
};