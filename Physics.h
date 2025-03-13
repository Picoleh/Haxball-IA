#pragma once
#define M_PI 3.14159265358979323846
#include<SFML/Graphics.hpp>
#include<time.h>
#include <cstdlib>
#include <random>
#include<iostream>
using namespace sf;

static class Physics{
private:
	static const int NUM_DIRECTIONS = 16;
public:
	static Vector2f getNormalVectorBetweenCircles(float dist, CircleShape a, CircleShape b);
	static float getDistanceBetweenCircles(CircleShape a, CircleShape b);
	static std::pair<Vector2f, Vector2f> handleCircleCollision(CircleShape a, CircleShape b, Vector2f velocityA, Vector2f velocityB, float massA, float massB, float e);
	static double getRandomNumberBetweenDefault();
	static double getRandomNumberBetween(float lower, float upper);
	static double getRandomNumber();
	static std::default_random_engine getRNG();
	static const Vector2f directions[16];
    static Vector2f angleToVector(float grau);

};


