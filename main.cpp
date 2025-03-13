
#include "Game.h"

int main(){
    Game game;
    int epoca = 1;
    while(game.isRunning()){
        game.update();
        game.render(epoca++);
    }
    return 0;
}