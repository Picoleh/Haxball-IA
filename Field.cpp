#include "Field.h"

// - Construtores
Field::Field(RenderWindow& window){
    outsideArea.setSize(Vector2f(window.getSize().x, 0.8f * window.getSize().y));
    outsideArea.setFillColor(Color(85, 85, 85, 255));

    insideArea.setSize(Vector2f(0.9f * outsideArea.getSize().x, 0.8f * outsideArea.getSize().y));
    insideArea.setPosition(Vector2f((outsideArea.getSize().x - insideArea.getSize().x) / 2.f, (outsideArea.getSize().y - insideArea.getSize().y) / 2.f));
    insideArea.setFillColor(Color(115, 115, 115, 255));
    insideArea.setOutlineColor(Color::White);
    insideArea.setOutlineThickness(3.5f);

    centerLine.setSize(Vector2f(3.5f, insideArea.getSize().y));
    centerLine.setPosition(Vector2f(insideArea.getPosition() + Vector2f(insideArea.getSize().x / 2.f, 0.f)));
    centerLine.setFillColor(Color::White);

    centerCircle.setRadius(0.05f * outsideArea.getSize().x);
    centerCircle.setPosition(Vector2f(insideArea.getPosition() + Vector2f(insideArea.getSize().x / 2.f, insideArea.getSize().y / 2.f) - Vector2f(centerCircle.getRadius(), centerCircle.getRadius())));
    centerCircle.setFillColor(Color::Transparent);
    centerCircle.setOutlineColor(Color::White);
    centerCircle.setOutlineThickness(3.5f);

    rightGoal.setSize(Vector2f(0.025f * outsideArea.getSize().x, 0.2f * outsideArea.getSize().y));
    rightGoal.setPosition(Vector2f(insideArea.getPosition() + Vector2f(insideArea.getSize().x + 3.5f, (insideArea.getSize().y / 2.f) - (rightGoal.getSize().y / 2.f))));
    rightGoal.setFillColor(Color::Transparent);
    rightGoal.setOutlineColor(Color::White);
    rightGoal.setOutlineThickness(3.5f);

    leftGoal.setSize(Vector2f(0.025f * outsideArea.getSize().x, 0.2f * outsideArea.getSize().y));
    leftGoal.setPosition(Vector2f(insideArea.getPosition() + Vector2f(-leftGoal.getSize().x - 3.5f, (insideArea.getSize().y / 2.f) - (rightGoal.getSize().y / 2.f))));
    leftGoal.setFillColor(Color::Transparent);
    leftGoal.setOutlineColor(Color::White);
    leftGoal.setOutlineThickness(3.5f);

    rightArea.setSize(Vector2f(0.1f * outsideArea.getSize().x, 0.55f * outsideArea.getSize().y));
    rightArea.setPosition(Vector2f(insideArea.getPosition() + Vector2f(insideArea.getSize().x - rightArea.getSize().x, (insideArea.getSize().y / 2.f) - (rightArea.getSize().y / 2.f))));
    rightArea.setFillColor(Color::Transparent);
    rightArea.setOutlineColor(Color::White);
    rightArea.setOutlineThickness(3.5f);

    leftArea.setSize(Vector2f(0.1f * outsideArea.getSize().x, 0.55f * outsideArea.getSize().y));
    leftArea.setPosition(Vector2f(insideArea.getPosition() + Vector2f(0.f, (insideArea.getSize().y / 2.f) - (rightArea.getSize().y / 2.f))));
    leftArea.setFillColor(Color::Transparent);
    leftArea.setOutlineColor(Color::White);
    leftArea.setOutlineThickness(3.5f);

    float traveRadius = 7.f;

    rightTraveCima.setRadius(traveRadius);
    rightTraveCima.setPosition(rightGoal.getPosition() - Vector2f(rightTraveCima.getRadius(), rightTraveCima.getRadius()));
    rightTraveCima.setFillColor(Color::White);
    rightTraveCima.setOutlineColor(Color::Black);
    rightTraveCima.setOutlineThickness(2.f);

    rightTraveBaixo.setRadius(traveRadius);
    rightTraveBaixo.setPosition(rightGoal.getPosition() + Vector2f(0.f, rightGoal.getSize().y) - Vector2f(rightTraveBaixo.getRadius(), rightTraveBaixo.getRadius()) );
    rightTraveBaixo.setFillColor(Color::White);
    rightTraveBaixo.setOutlineColor(Color::Black);
    rightTraveBaixo.setOutlineThickness(2.f);

    leftTraveCima.setRadius(traveRadius);
    leftTraveCima.setPosition(leftGoal.getPosition() + Vector2f(leftGoal.getSize().x, 0.f) - Vector2f(leftTraveCima.getRadius(), leftTraveCima.getRadius()));
    leftTraveCima.setFillColor(Color::White);
    leftTraveCima.setOutlineColor(Color::Black);
    leftTraveCima.setOutlineThickness(2.f);

    leftTraveBaixo.setRadius(traveRadius);
    leftTraveBaixo.setPosition(leftGoal.getPosition() + Vector2f(leftGoal.getSize().x, leftGoal.getSize().y) - Vector2f(leftTraveBaixo.getRadius(), leftTraveBaixo.getRadius()));
    leftTraveBaixo.setFillColor(Color::White);
    leftTraveBaixo.setOutlineColor(Color::Black);
    leftTraveBaixo.setOutlineThickness(2.f);
}
// *

// - Acessos
Vector2f Field::getFieldCenter(){
    return centerCircle.getPosition() + Vector2f(centerCircle.getRadius() - 3.5f, centerCircle.getRadius() - 3.5f);
}

RectangleShape Field::getOutsideShape(){
    return this->outsideArea;
}

RectangleShape Field::getInsideShape(){
    return this->insideArea;
}

RectangleShape Field::getLeftGoalShape(){
    return this->leftGoal;
}

RectangleShape Field::getRightGoalShape(){
    return this->rightGoal;
}

std::vector<CircleShape> Field::getTraves(){
    std::vector<CircleShape> traves = { leftTraveBaixo, leftTraveCima, rightTraveBaixo, rightTraveCima };
    return traves;
}
// *

// - Funções
void Field::render(RenderTarget& target){
    target.draw(outsideArea);
    target.draw(insideArea);
    target.draw(centerLine);
    target.draw(centerCircle);
    target.draw(rightGoal);
    target.draw(leftGoal);
    target.draw(rightArea);
    target.draw(leftArea);
    target.draw(rightTraveCima);
    target.draw(rightTraveBaixo);
    target.draw(leftTraveCima);
    target.draw(leftTraveBaixo);
}
// *
