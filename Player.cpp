#include "Player.h"

// - Construtores
Player::Player(float radius, float outlineThickness, Vector2f spawnPos, Field* field){
	this->field = field;
	this->shape.setPosition(spawnPos);
	this->shape.setRadius(radius);
	this->shape.setFillColor(Color::Blue);
	this->shape.setOutlineColor(Color::Black);
	this->shape.setOutlineThickness(outlineThickness);

	this->velocity.x = 0;
	this->velocity.y = 0;
	this->maxSpeed = 2.5f;
	this->acceleration = 0.12f;
	this->deceleration = 0.15f;

	this->kicked = false;
}
// *

// - Acessos
CircleShape Player::getShape(){
	return this->shape;
}

float Player::getMass(){
	return this->playerMass;
}

Vector2f Player::getVelocity(){
	return this->velocity;
}

void Player::setVelocity(Vector2f velocity){
	this->velocity = velocity;
}

bool Player::canKick(){
	return !this->kicked;
}

float Player::getRealRadius(){
	return this->shape.getRadius() + (this->shape.getOutlineThickness() / 2.f);
}

Vector2f Player::getCenterPos(){
	return this->shape.getPosition() + Vector2f(this->getRealRadius(), this->getRealRadius());
}
// *


Vector2f Player::getRaycast(Vector2f position, Vector2f direction, std::vector<Player*> players,Ball ball,Field field){
	// Percorre a linha do raycast em pequenos passos
	while(field.getInsideShape().getGlobalBounds().contains(position)){
		position += direction; // Avança na direção

		// Verifica colisão com os jogadores
		for(Player* player : players){
			if(player == this) continue; // Pula o proprio player
			Vector2f playerPos = player->getCenterPos();
			float radius = player->getRealRadius();
			if(std::hypot(position.x - playerPos.x, position.y - playerPos.y) <= radius){
				break;
			}
		}

		// Verifica colisão com a bola
		Vector2f ballPos = ball.getCenterPos();
		if(std::hypot(position.x - ballPos.x, position.y - ballPos.y) <= ball.getRealRadius()){
			break;
		}
	}

	return position;
}

// - Funções
void Player::kick(){
	kicked = true;
}

void Player::updateSpeed(float& speed, bool keyPressed, float direction){
	if(keyPressed){
		if((direction < 0 && speed > -maxSpeed) || (direction > 0 && speed < maxSpeed)){
			if(speed * direction == 1)
				speed += direction * acceleration;
			else
				speed += direction * (acceleration + 0.08f);
		}
	}
	else{
		if(speed != 0){
			speed += (speed < 0 ? deceleration : -deceleration);
			if(std::abs(speed) < deceleration){
				speed = 0;
			}
		}
	}
}

void Player::updateFromInput(){
	if(Keyboard::isKeyPressed(Keyboard::A)){
		updateSpeed(this->velocity.x, true, -1.0f);
	}
	else if(Keyboard::isKeyPressed(Keyboard::D)){
		updateSpeed(this->velocity.x, true, 1.0f);
	}
	else{
		updateSpeed(this->velocity.x, false, 0.0f);
	}

	if(Keyboard::isKeyPressed(Keyboard::W)){
		updateSpeed(this->velocity.y, true, -1.0f);
	}
	else if(Keyboard::isKeyPressed(Keyboard::S)){
		updateSpeed(this->velocity.y, true, 1.0f);
	}
	else{
		updateSpeed(this->velocity.y, false, 0.0f);
	}

	shape.move(this->velocity.x, this->velocity.y);


	if(!Keyboard::isKeyPressed(Keyboard::Space))
		kicked = false;

	if(Keyboard::isKeyPressed(Keyboard::Space) && !kicked)
		shape.setOutlineColor(Color::White);
	else
		shape.setOutlineColor(Color::Black);
}

void Player::WallCollision(Field& arena){
	// Variaveis
	Vector2f playerPos = this->shape.getPosition();
	Vector2f arenaOutsidePos = arena.getOutsideShape().getPosition();
	float arenaOutsideWidth = arena.getOutsideShape().getSize().x;
	float arenaOutsideHeight = arena.getOutsideShape().getSize().y;
	float playerRadius = this->getRealRadius();
	// ------------------------------------------------------------
	// Calculos
	if(playerPos.x <= arenaOutsidePos.x)
		playerPos = Vector2f(arenaOutsidePos.x, playerPos.y);
	else if(playerPos.x + 2 * playerRadius >= arenaOutsidePos.x + arenaOutsideWidth)
		playerPos = Vector2f(arenaOutsidePos.x + arenaOutsideWidth - 2 * playerRadius, playerPos.y);

	if(playerPos.y <= arenaOutsidePos.y)
		playerPos = Vector2f(playerPos.x, arenaOutsidePos.y);
	else if(playerPos.y + 2 * playerRadius > arenaOutsidePos.y + arenaOutsideHeight)
		playerPos = Vector2f(playerPos.x, arenaOutsidePos.y + arenaOutsideHeight - 2 * playerRadius);

	this->shape.setPosition(playerPos);
}

void Player::TraveCollision(Field& arena){
	for(auto& trave : arena.getTraves()){
		// Variaveis
		float traveRadius = trave.getRadius();
		float playerRadius = this->getRealRadius();
		float distCentros = Physics::getDistanceBetweenCircles(trave, this->shape);
		// ----------------------------------------------------------
		// Calculos
		if(distCentros <= (traveRadius + playerRadius)){
			Vector2f vetNormal = Physics::getNormalVectorBetweenCircles(distCentros, trave, this->shape);
			std::pair<Vector2f, Vector2f> impulsos = Physics::handleCircleCollision(trave, this->shape, Vector2f(0.f, 0.f), this->velocity, 1.f, this->playerMass, 0.1f);
			this->velocity -= impulsos.second;

			// Overlap
			float overlap = (traveRadius + playerRadius) - distCentros;
			this->shape.move(-vetNormal.x * overlap, -vetNormal.y * overlap);

			break;
		}
	}
}

void Player::BallCollision(Ball& ball){
	// Variaveis
	CircleShape playerShape = this->getShape();
	CircleShape ballShape = ball.getShape();
	float dist = Physics::getDistanceBetweenCircles(ballShape, playerShape);
	float ballRadius = ball.getRealRadius();
	float playerRadius = this->getRealRadius();

	// Calculos
	Vector2f vetNormal = Physics::getNormalVectorBetweenCircles(dist, ballShape, playerShape);
	if(dist <= ballRadius + playerRadius){
		std::pair<Vector2f, Vector2f> impulsos = Physics::handleCircleCollision(ballShape, playerShape, ball.getVelocity(), this->getVelocity(), ball.getMass(), this->getMass(), 0.5f);
		ball.setVelocity(ball.getVelocity() + impulsos.first);
		this->setVelocity(this->getVelocity() - impulsos.second);

		// Overlap
		float overlap = (ballRadius + playerRadius) - dist;
		ball.getShape().move(vetNormal.x * (overlap / 2.f), vetNormal.y * (overlap / 2.f));
		playerShape.move(-vetNormal.x * (overlap / 2.f), -vetNormal.y * (overlap / 2.f));

		// Chute
		if(Keyboard::isKeyPressed(Keyboard::Space) && this->canKick()){
			Vector2f impulsoChute = 4.f * vetNormal;
			ball.setVelocity(ball.getVelocity() + impulsoChute);
			this->kick();
		}
	}
}

void Player::PlayerCollision(std::vector<Player*> players){
	for(Player* otherPlayer : players){
		if(otherPlayer == this) continue; // Pula o proprio player

		// Variaveis
		CircleShape playerShape = this->getShape();
		CircleShape otherPlayerShape = otherPlayer->getShape();
		float dist = Physics::getDistanceBetweenCircles(otherPlayerShape, playerShape);
		float playerRadius = this->getRealRadius();
		float otherPlayerRadius = otherPlayer->getRealRadius();

		// Calculos
		Vector2f vetNormal = Physics::getNormalVectorBetweenCircles(dist, otherPlayerShape, playerShape);
		if(dist <= otherPlayerRadius + playerRadius){
			std::pair<Vector2f, Vector2f> impulsos = Physics::handleCircleCollision(otherPlayerShape, playerShape, otherPlayer->getVelocity(), this->getVelocity(), otherPlayer->getMass(), this->getMass(), 0.5f);
			//otherPlayer->setVelocity(otherPlayer->getVelocity() + impulsos.first);
			this->setVelocity(this->getVelocity() - impulsos.second);

			// Overlap
			float overlap = (otherPlayerRadius + playerRadius) - dist;
			//otherPlayer->getShape().move(vetNormal.x * (overlap / 2.f), vetNormal.y * (overlap / 2.f));
			this->shape.move(-vetNormal.x * (overlap / 2.f), -vetNormal.y * (overlap / 2.f));
		}
	}
}

void Player::updateCollision(Field& arena, Ball& ball, std::vector<Player*> players){
	this->WallCollision(arena);
	this->TraveCollision(arena);
	this->BallCollision(ball);
	this->PlayerCollision(players);
}

void Player::updateRaycasts(Field& arena, Ball& ball, std::vector<Player*> players){
	Vector2f posInicial = this->getCenterPos();
	
	for(Vector2f direction : Physics::directions){
		raycasts.push_back(getRaycast(posInicial, direction, players, ball, *field));
	}
}

void Player::update(Field& arena, Ball& ball, std::vector<Player*> players){
	this->updateFromInput();
	this->updateCollision(arena, ball, players);
	this->updateRaycasts(arena, ball, players);
}

void Player::render(RenderTarget& target){
	target.draw(this->shape);
	/*for(const auto& endPoint : raycasts){
		Vertex ray[] = {
			Vertex(this->getCenterPos(), Color::Yellow),
			Vertex(endPoint, sf::Color::Yellow)
		};
		target.draw(ray, 2, sf::Lines);
	}*/
	raycasts.clear();
}
// *
