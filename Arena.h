#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
using namespace sf;

class Arena{
private:
	Texture texture;
	Sprite sprite;
	RectangleShape Outside;
public:
	// - Construtores
	Arena(RenderWindow* window);
	// *
	// - Acessos
	Sprite getSprite();
	RectangleShape getShape();

	// *
	void render(RenderTarget& target);
	// - Funções
};

