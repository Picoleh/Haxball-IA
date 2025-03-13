#include "Ball.h"

// - Construtores
Ball::Ball(Field arena, float radius, float outlineThickness){
	this->shape.setRadius(radius);
	this->shape.setPosition(arena.getFieldCenter());
	this->shape.setFillColor(Color::Yellow);
	this->shape.setOutlineColor(Color::Black);
	this->shape.setOutlineThickness(outlineThickness);

	this->velocity.x = 0.f;
	this->velocity.y = 0.f;
	this->deceleration = 0.01f;
}
// *

// - Acessos
Vector2f Ball::getVelocity(){
	return this->velocity;
}
float Ball::getRealRadius(){
	return this->shape.getRadius() + this->shape.getOutlineThickness();
}
CircleShape Ball::getShape(){
	return this->shape;
}

Vector2f Ball::getCenterPos(){
	return this->shape.getPosition() + Vector2f(this->getRealRadius(), this->getRealRadius());
}

float Ball::getMass(){
	return this->ballMass;
}
void Ball::setVelocity(Vector2f velocity){
	this->velocity = velocity;
}
// *

// - Funções
void Ball::arenaCollision(Field& arena){
	// Variaveis
	float ballRadius = this->getRealRadius();
	Vector2f arenaSize = arena.getInsideShape().getSize();
	Vector2f leftGoalSize = arena.getLeftGoalShape().getSize();
	Vector2f rightGoalSize = arena.getRightGoalShape().getSize();

	Vector2f ballPos = this->shape.getPosition();
	Vector2f arenaPos = arena.getInsideShape().getPosition();
	Vector2f leftGoalPos = arena.getLeftGoalShape().getPosition();
	Vector2f RightGoalPos = arena.getRightGoalShape().getPosition();

	Vector2f ballVelocity = this->velocity;


	for(auto& trave : arena.getTraves()){
		// Variaveis
		float traveRadius = trave.getRadius();
		float playerRadius = this->getRealRadius();
		float distCentros = Physics::getDistanceBetweenCircles(trave, this->shape);
		// ----------------------------------------------------------
		// Calculos
		if(distCentros <= (traveRadius + playerRadius)){
			Vector2f vetNormal = Physics::getNormalVectorBetweenCircles(distCentros, trave, this->shape);
			std::pair<Vector2f, Vector2f> impulsos = Physics::handleCircleCollision(trave, this->shape, Vector2f(0.f, 0.f), this->velocity, 1.f, this->ballMass, 1.f);
			this->velocity -= impulsos.second;

			// Overlap
			float overlap = (traveRadius + playerRadius) - distCentros;
			this->shape.move(-vetNormal.x * overlap, -vetNormal.y * overlap);

			break;
		}
	
	}

	if(ballPos.y >= leftGoalPos.y && ballPos.y <= leftGoalPos.y + leftGoalSize.y){ // Regiao do gol, desabilita colisoes com paredes
		if(ballPos.x <= leftGoalPos.x + 0.5f * leftGoalSize.x)
			std::cout << "GOl esquerda\n";
		else if(ballPos.x >= RightGoalPos.x + 0.5f * rightGoalSize.x)
			std::cout << "Gol direitra\n";
	}
	else{ // habilita colisoes com paredes

		if(ballPos.x <= arenaPos.x){  // Parede esquerda
			this->velocity.x = -0.8f * this->velocity.x;
			ballPos = Vector2f(arenaPos.x, ballPos.y);
		}
		else if((ballPos.x + 2 * ballRadius) >= (arenaPos.x + arenaSize.x)){ // Parede direita
			this->velocity.x = -0.8f * this->velocity.x;
			ballPos = Vector2f((arenaPos.x + arenaSize.x) - 2 * ballRadius, ballPos.y);
		}

		if(ballPos.y <= arenaPos.y){ // Parede cima
			this->velocity.y = -0.8f * this->velocity.y;
			ballPos = Vector2f(ballPos.x, arenaPos.y);
		}
		else if((ballPos.y + 2 * ballRadius) >= (arenaPos.y + arenaSize.y)){ // Parede baixo
			this->velocity.y = -0.8f * this->velocity.y;
			ballPos = Vector2f(ballPos.x, (arenaPos.y + arenaSize.y) - 2 * ballRadius);
		}

		this->shape.setPosition(ballPos);
	}
}

//void Ball::playerCollision(Player& player){
//	// Variaveis
//	CircleShape playerShape = player.getShape();
//	float dist = Physics::getDistanceBetweenCircles(shape, playerShape);
//	float ballRadius = this->getRealRadius();
//	float playerRadius = player.getRealRadius();
//
//	// Calculos
//	Vector2f vetNormal = Physics::getNormalVectorBetweenCircles(dist, this->shape, playerShape);
//	if(dist <= ballRadius + playerRadius){
//		std::pair<Vector2f, Vector2f> impulsos = Physics::handleCircleCollision(this->shape, player.getShape(), this->velocity, player.getVelocity(), this->ballMass, player.getMass(), 0.5f);
//		this->velocity += impulsos.first;
//		player.setVelocity(player.getVelocity() - impulsos.second);
//
//		// Overlap
//		float overlap = (ballRadius + playerRadius) - dist;
//		this->shape.move(vetNormal.x * (overlap / 2.f), vetNormal.y * (overlap / 2.f));
//		playerShape.move(-vetNormal.x * (overlap / 2.f), -vetNormal.y * (overlap / 2.f));
//	}
//
//	if(dist - 2.f <= ballRadius + playerRadius){
//		// Chute
//		if(Keyboard::isKeyPressed(Keyboard::Space) && player.canKick()){
//			Vector2f impulsoChute = 4.f * vetNormal;
//			this->velocity += impulsoChute;
//			player.kick();
//		}
//	}
//}

void Ball::updateCollision(Field& arena){
	// Colisões com Arena
	arenaCollision(arena);
	
	// Colisões com Players
	//playerCollision(player);
}

void Ball::updatePos(){
	shape.move(this->velocity.x, this->velocity.y);
	updateSpeed(this->velocity.x);
	updateSpeed(this->velocity.y);
}

void Ball::updateSpeed(float& speed){
	if(speed != 0){
		//speed += (speed < 0 ? deceleration : -deceleration);
		speed = speed * 0.99f;
		if(std::abs(speed) < deceleration){
			speed = 0;
		}
	}
}

void Ball::update(Field& arena){
	this->updatePos();
	this->updateCollision(arena);
}

void Ball::render(RenderTarget& target){
	target.draw(this->shape);
}
// *