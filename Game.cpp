#include "Game.h"

// - Construtores
Game::Game(){
	this->initVars();
	this->initWindow();
	std::srand(std::time(nullptr));
}

Game::~Game(){
	delete this->window;
	for(Player* player : players){
		delete player;
	}
	//delete this->arena;
	delete this->ball;
	delete this->field;
}
// *

// - Acessos
const bool Game::isRunning(){
	return this->window->isOpen();
}
// *

// - Funções
void Game::initVars(){
	this->window = nullptr;
	//this->arena = nullptr;
	this->ball = nullptr;
	this->field = nullptr;
	//this->rede = nullptr;
}

void Game::initWindow(){
	//VideoMode v = VideoMode(1728,972);
	VideoMode v = VideoMode::getDesktopMode();
	this->window = new RenderWindow(v, "PicoBall", Style::Close | Style::Titlebar);
	this->window->setFramerateLimit(60);
	
	//this->arena = new Arena(this->window);
	this->field = new Field(*this->window);

	this->ball = new Ball(*this->field, 6.f, 2.f);

	//this->player = new Player(15.f, 3.f, this->field);

	players.push_back(new Player(15.f, 3.f, Vector2f(400.f, 600.f), this->field));
	players.push_back(new Player(15.f, 3.f, Vector2f(700.f, 600.f), this->field));
	players.push_back(new Player(15.f, 3.f, Vector2f(1000.f, 600.f), this->field));

	cell.setSize(Vector2f(100.f, 50.f));
	cell.setOutlineThickness(1);
	cell.setOutlineColor(sf::Color::Black);

	for(int z = 1; z <= 50; z++){
		this->redes.push_back(RedeNeural(1, 3, 2, 1, z));
	}

	if(!fonte.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")){
		std::cout << "Erro fonte";
	}
}

void Game::updateEvents(){
	while(this->window->pollEvent(this->ev)){
		switch(this->ev.type){
		case Event::Closed:
			this->window->close();
			break;
		}
	}
}

void Game::update(){
	this->updateEvents();
	this->ball->update(*this->field);
	for(Player* player : players){
		player->update(*this->field, *this->ball, players);
	}
	//std::cout << "(" << Mouse::getPosition(*this->window).x << "," << Mouse::getPosition(*this->window).y << ")\n";
}

void Game::render(int epoca){
	this->window->clear();

	//startGame(epoca);
	this->field->render(*this->window);
	this->ball->render(*this->window);
	for(Player* player : players){
		player->render(*this->window);
	}
	//this->arena->render(*this->window);

	this->window->display();
}

void Game::startGame(int epoca){
	vector<vector<double>> inputs = { {0,0,0}, {0,0,1}, {0,1,0}, {0,1,1}, {1,0,0},{1,0,1},{1,1,0},{1,1,1} };
	vector<double> outputs = { 0, 1, 1, 0, 1, 0, 0, 1 };
	//vector<vector<double>> inputs = { {0,0}, {0,1}, {1,0}, {1,1}};
	//vector<double> outputs = { 0, 1, 1, 0 };
	//vector<vector<double>> inputs = { {0,0,0}, {0,0,1}, {0,1,0}, {0,1,1}, {1,0,0},{1,0,1},{1,1,0},{1,1,1} };
	//vector<double> outputs = { 0, 0, 0, 0, 0, 0, 0, 1 };

	//std::cout << "Epoca " << i++ << "\n";
	for(int j = 0; j < inputs.size(); j++){
		for(int k = 0; k < redes.size(); k++){
			redes[k].updateInputs(inputs[j]);
			redes[k].calcSaidas();
			vector<double> saidas = redes[k].getSaidas();
			for(int l = 0; l < saidas.size(); l++){
				if(saidas[0] == outputs[j])
					redes[k].pontuacao++;
			}
		}
	}
	sort(redes.begin(), redes.end(), [](const RedeNeural& a, const RedeNeural& b){
		return a.pontuacao > b.pontuacao;
		 });

	if(redes[0].pontuacao == outputs.size()){
		std::cout << " Rede " << redes[0].id << " venceu na epoca " << epoca << "\n";
		int trash;
		cin >> trash;
		return;
	}

	shuffleBest();

	printaTable(10);

	randomMutations();

	for(RedeNeural& rede : redes){
		rede.pontuacao = 0;
	}
}

void Game::randomMutations(){
	int nMelhores = (int)(0.1 * redes.size()); // Top 10%
	for(int i = 0; i < nMelhores; i++){ // Pega n melhores redes
		for(int j = i + nMelhores; j < redes.size(); j += nMelhores){ // Associa cada outra redes com uma das melhores
			redes.at(j).copyPesos(redes.at(i));
		}
	}

	for(int j = nMelhores; j < redes.size(); j++){

		vector<Camada> camadas = redes.at(j).getCamadas();

		int qtdMutations = (rand() % redes.at(j).getQtdPesos()) + 1; // Num entre 1 e qtdPesos
		for(int k = 0; k < qtdMutations; k++){
			int c = rand() % camadas.size();				// Camada aleatoria	  --. Num entre 0 e camadas.size - 1
			int n = rand() % camadas[c].neuronios.size();	// Neuronio aleatorio --. Num entre 0 e neuronios.size - 1
			int p = rand() % redes.at(j).getQtdPesos(c);	// Peso aleatorio     --. Num entre 0 e QtdPesos da camada - 1

			// O que fazer?
			switch((int)(Physics::getRandomNumberBetween(0, 3))){
			case 0:{ // Novo num aleatorio
				double number = Physics::getRandomNumberBetweenDefault();
				redes.at(j).updatePeso(c, n, p, number);
			}break;
			case 1:{ // multiplicação
				double number = Physics::getRandomNumberBetween(0.5, 1.5); // [0.5 , 1.5]
				redes.at(j).updatePeso(c, n, p, camadas[c].neuronios[n].pesos[p] * number);
			}break;
			case 2:{ // Soma
				double number = Physics::getRandomNumberBetweenDefault() / 2.0;
				redes.at(j).updatePeso(c, n, p, camadas[c].neuronios[n].pesos[p] + number);
			}break;
			default:
				break;
			}
		}
	}
}

void Game::shuffleBest(){
	int i = 1;
	for(i; i < redes.size(); i++){
		if(redes.at(i).pontuacao != redes.at(0).pontuacao)
			break;
	}

	std::shuffle(redes.begin(), redes.begin() + i, Physics::getRNG());

	return;
}

void Game::printaTable(int offset){
	for(int row = 0; row < redes[0].getQtdPesos() + 1; row++){
		for(int col = 0; col < 1; col++){
			cell.setPosition(col * 100 + offset, row * 50 + 20);
			this->window->draw(cell);
			// Adicionar texto dentro da célula
			Text text;
			text.setFont(fonte);
			if(row != redes[0].getQtdPesos())
				text.setString(String(to_string(redes[col].getPeso(row))));
			else
				text.setString(String(to_string(redes[col].pontuacao)));
			text.setCharacterSize(15);
			text.setFillColor(sf::Color::Red);
			text.setPosition(col * 100 + offset + 10, row * 50 + 30); // Pequeno ajuste para centralizar
			this->window->draw(text);
		}
	}
}

// *
