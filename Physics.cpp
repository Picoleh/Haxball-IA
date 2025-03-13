#include "Physics.h"

Vector2f Physics::getNormalVectorBetweenCircles(float dist, CircleShape a, CircleShape b){
	// Variaveis
	float radiusA = a.getRadius() + a.getOutlineThickness();
	float radiusB = b.getRadius() + b.getOutlineThickness();

	Vector2f vetCentros = (a.getPosition() + Vector2f(radiusA, radiusA)) - (b.getPosition() + Vector2f(radiusB, radiusB));

	return vetCentros / dist;
}

float Physics::getDistanceBetweenCircles(CircleShape a, CircleShape b){
	// Variaveis
	float radiusA = a.getRadius() + (a.getOutlineThickness() / 2.f);
	float radiusB = b.getRadius() + (b.getOutlineThickness() / 2.f);

	Vector2f posA = a.getPosition() + Vector2f(radiusA, radiusA);
	Vector2f posB = b.getPosition() + Vector2f(radiusB, radiusB);

	Vector2f vetCentros = posA - posB;

	// Calculos
	return std::sqrt(vetCentros.x * vetCentros.x + vetCentros.y * vetCentros.y);
}

std::pair<Vector2f, Vector2f> Physics::handleCircleCollision(CircleShape a, CircleShape b, Vector2f velocityA, Vector2f velocityB, float massA, float massB, float e){
	// Variaveis
	float radiusA = a.getRadius() + a.getOutlineThickness();
	float radiusB = b.getRadius() + b.getOutlineThickness();
	float distCentros = getDistanceBetweenCircles(a, b);
	std::pair<Vector2f, Vector2f> impulsos = std::make_pair(Vector2f(0.f,0.f), Vector2f(0.f,0.f));
	// Calculos
	if(distCentros <= (radiusA + radiusB)){
		Vector2f vetNormal = getNormalVectorBetweenCircles(distCentros, a, b);
		Vector2f velRelativa = velocityA - velocityB;
		float veloNormal = velRelativa.x * vetNormal.x + velRelativa.y * vetNormal.y;

		// Rebatimeto bola
		if(veloNormal < 0.f){
			float impulso = (-(1 + 0.5f) * veloNormal) / (1 / massA + 1 / massB);

			impulsos.first = impulso * vetNormal / massA;
			impulsos.second = impulso * vetNormal / massB;
		}
	}

	return impulsos;
}

double Physics::getRandomNumberBetweenDefault(){
	std::random_device rd; // Gera uma seed aleatória
	std::default_random_engine rng(rd());
	//std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist(-10.0, 10.0);
	return dist(rng);
}

double Physics::getRandomNumberBetween(float lower, float upper){
	std::random_device rd; // Gera uma seed aleatória
	std::default_random_engine rng(rd());
	//std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist(lower, upper);
	return dist(rng);
}

double Physics::getRandomNumber(){
	std::random_device rd;
	std::default_random_engine rng(rd());

	return rng();
}

std::default_random_engine Physics::getRNG(){
	std::random_device rd;
	std::default_random_engine rng(rd());
	return rng;
}

Vector2f Physics::angleToVector(float grau){
	float radians = grau * (M_PI / 180.0f);
	return sf::Vector2f(std::cos(radians), std::sin(radians));
}

const sf::Vector2f Physics::directions[NUM_DIRECTIONS] = {
	angleToVector(0),     // Norte (N)
	angleToVector(22.5f), // Norte-Nordeste (NNE)
	angleToVector(45),    // Nordeste (NE)
	angleToVector(67.5f), // Leste-Nordeste (ENE)
	angleToVector(90),    // Leste (E)
	angleToVector(112.5f),// Leste-Sudeste (ESE)
	angleToVector(135),   // Sudeste (SE)
	angleToVector(157.5f),// Sul-Sudeste (SSE)
	angleToVector(180),   // Sul (S)
	angleToVector(202.5f),// Sul-Sudoeste (SSO)
	angleToVector(225),   // Sudoeste (SO)
	angleToVector(247.5f),// Oeste-Sudoeste (OSO)
	angleToVector(270),   // Oeste (O)
	angleToVector(292.5f),// Oeste-Noroeste (ONO)
	angleToVector(315),   // Noroeste (NO)
	angleToVector(337.5f) // Norte-Noroeste (NNO)
};



