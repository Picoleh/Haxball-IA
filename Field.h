#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
using namespace sf;

class Field{
private:
    RectangleShape outsideArea;
    RectangleShape insideArea;
    RectangleShape centerLine;
    CircleShape centerCircle;
    RectangleShape rightGoal;
    RectangleShape leftGoal;
    RectangleShape rightArea;
    RectangleShape leftArea;
    CircleShape rightTraveCima;
    CircleShape rightTraveBaixo;
    CircleShape leftTraveCima;
    CircleShape leftTraveBaixo;


public:
    // - Construtores
    Field(RenderWindow& window);
    // *

    // - Acessos
    Vector2f getFieldCenter();
    RectangleShape getOutsideShape();
    RectangleShape getInsideShape();
    RectangleShape getLeftGoalShape();
    RectangleShape getRightGoalShape();
    std::vector<CircleShape> getTraves();
    // *

    // - Funções
    void render(RenderTarget& target);
    // *
};

