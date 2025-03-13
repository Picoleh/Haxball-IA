#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include "Arena.h"
#include "Field.h"
#include "Physics.h"
using namespace sf;

class Ball{
private:
	CircleShape shape;
	float deceleration;
	Vector2f velocity;
	const float coefRestituicao = 0.2f;
	const float ballMass = 0.7f;
public:
	// - Construtores
	Ball(Field arena, float radius, float outlineThickness);
	// *
	// - Acessos
	Vector2f getVelocity();
	float getRealRadius();
	CircleShape getShape();
	Vector2f getCenterPos();
	float getMass();
	void setVelocity(Vector2f velocity);
	// *
	// - Funções
	//void playerCollision(Player& player);
	void arenaCollision(Field& arena);
	void updateCollision(Field& arena);
	void updatePos();
	void updateSpeed(float& speed);
	void update(Field& arena);
	void render(RenderTarget& target);
	// *
};

