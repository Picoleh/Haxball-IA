#include "Arena.h"

// - Construtores
Arena::Arena(RenderWindow* window){
	/*this->shape.setSize(Vector2f(window->getSize().x * 0.75, window->getSize().y * 0.95));
	this->shape.setFillColor(Color::Cyan);
	this->shape.setOutlineThickness(5.f);
	this->shape.setOutlineColor(Color::Yellow);*/
	this->sprite.setPosition(Vector2f(0.f, 40.f));

	this->texture.loadFromFile("Textures/campo.png");
	this->sprite.setTexture(this->texture);

	this->Outside.setSize(Vector2f(this->sprite.getGlobalBounds().width, this->sprite.getGlobalBounds().height + 80.f));
	this->Outside.setFillColor(Color(85, 85, 85, 255));
}
// *

// - Acessos
Sprite Arena::getSprite(){
	return this->sprite;
}

RectangleShape Arena::getShape(){
	return this->Outside;
}
// *

// - Funções
void Arena::render(RenderTarget& target){
	target.draw(this->Outside);
	target.draw(this->sprite);
}
//*
