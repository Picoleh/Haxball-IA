#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <algorithm>
#include <time.h>
#include <cstdlib>
#include<vector>
#include "Player.h"
#include "Field.h"
#include "Ball.h"
#include "RedeNeural.h"
using namespace sf;

class Game{
private:
	RenderWindow* window;
	Event ev;
	std::vector<Player*> players;
	Ball* ball;
	Field* field;
	RectangleShape cell;
	Font fonte;
	//RedeNeural* rede;
	void initVars();
	void initWindow();
public:
	// - Construtores
	vector<RedeNeural> redes;
	Game();
	virtual ~Game();
	// *
	// - Acessos
	const bool isRunning();
	// *
	// - Funções
	void updateEvents();
	void update();
	void render(int epoca);
	void startGame(int epoca);
	void randomMutations();
	void shuffleBest();
	void printaTable(int offset);
	CircleShape getBall();
	// *
};

