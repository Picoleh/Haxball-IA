#pragma once

#include <SFML/Graphics.hpp>
#include "Arena.h"
#include "Field.h"
#include "Ball.h"
#include "Physics.h"
#include<iostream>
#include<utility>
#include<vector>
using namespace sf;

class Player{
private:
	CircleShape shape;
	float acceleration, deceleration, maxSpeed;
	Vector2f velocity;
	bool kicked;
	const float playerMass = 1.f;
	std::vector<Vector2f> raycasts;
	std::shared_ptr<Ball> ball;
	Field* field;
public:
	// - Construtores
	Player(float radius, float outlineThickness,Vector2f spawnPos, Field* field);
	// *
	// - Acessos
	CircleShape getShape();
	float getMass();
	Vector2f getVelocity();
	void setVelocity(Vector2f velocity);
	bool canKick();
	float getRealRadius();
	Vector2f getCenterPos();
	// *
	// - Funções
	Vector2f getRaycast(Vector2f origin, Vector2f direction, std::vector<Player*> players, Ball ball, Field field);
	void kick();

	void WallCollision(Field& arena);
	void TraveCollision(Field& arena);
	void BallCollision(Ball& ball);
	void PlayerCollision(std::vector<Player*> players);
	void updateCollision(Field& arena, Ball& ball, std::vector<Player*> players);

	void update(Field& arena, Ball& ball, std::vector<Player*> players);
	void updateFromInput();
	void updateRaycasts(Field& arena, Ball& ball, std::vector<Player*> players);
	void updateSpeed(float& speed, bool keyPressed, float direction);

	void render(RenderTarget& target);
	// *
};

