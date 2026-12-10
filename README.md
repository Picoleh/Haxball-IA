# PicoBall: Haxball-style soccer with neuroevolution

A 2D soccer game written in C++ with [SFML](https://www.sfml-dev.org/), inspired by Haxball, built as a playground for training AI players with a **genetic algorithm** and a hand-written **neural network**.

> **Status: early work in progress.** The game physics are already playable by hand, and the genetic algorithm and neural network exist as a standalone module tested on a toy problem. The two parts are **not connected yet**, so AI players cannot play matches so far. See the [roadmap](#roadmap).

## What's implemented

### Game (playable)

- Soccer field with center line and circle, penalty areas, goals and circular goalposts
- Player with acceleration and deceleration, colliding with walls, goalposts, the ball and other players
- Ball with mass, friction, wall bounces and goalpost collisions
- Kick mechanic: hold Space while touching the ball
- Goal detection on both sides
- 16-direction raycast helper for player sensors (written but disabled, see the roadmap)

**Controls**

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move the player |
| `Space` | Kick the ball (the player outline turns white while a kick is available) |

### Neuroevolution engine

- **Neural network** (`RedeNeural`): feed-forward network with configurable number of hidden layers and neurons. Weights are initialized randomly in `[-10, 10]`. The activation is a hard threshold on the sigmoid, so every neuron outputs `0` or `1` (a ReLU is also defined but not used yet).
- **Genetic algorithm** (in `Game`): a population of 50 networks evolved epoch by epoch.
  1. **Evaluation:** each network receives a fitness score.
  2. **Ranking:** networks are sorted by score, and ties at the top are shuffled so the same network does not always win them.
  3. **Elitism and selection:** the top 10% are kept unchanged and every other network is overwritten with a copy of one of them.
  4. **Mutation:** each copied network gets a random number of weight mutations. Each mutation either replaces the weight with a new random value, multiplies it by a factor in `[0.5, 1.5]`, or adds a random value in `[-5, 5]`.
  5. The loop stops when a network reaches the maximum score.

The evolutionary loop is currently exercised on a toy benchmark, the 3-bit parity truth table, using a 3-2-1 network (`Game::startGame`). It is turned off by default.

To run it, uncomment the `startGame(epoca);` line in `Game::render` (`Game.cpp`). When a network reaches the maximum score, the console prints its id and the epoch and waits for a key press.

## Building

The project was developed on Windows and has not been tested on other platforms.

**Requirements**

- A C++ compiler (for example Visual Studio)
- [SFML 2.x](https://www.sfml-dev.org/download.php), matching your compiler (the code uses the SFML 2 API and is not compatible with SFML 3)

**Steps**

1. Create a C++ project and add all `.cpp` and `.h` files from this repository.
2. Add the SFML `include` and `lib` directories to the project.
3. Link `sfml-graphics`, `sfml-window` and `sfml-system` (use the `-d` variants in Debug).
4. Copy the SFML DLLs next to the executable.
5. Build and run. The game opens a window titled "PicoBall" using the desktop resolution.

## Project structure

| File | Purpose |
| --- | --- |
| `main.cpp` | Entry point and main loop |
| `Game.h` / `Game.cpp` | Window, game entities, rendering and the genetic algorithm (`startGame`, `randomMutations`, `shuffleBest`) |
| `RedeNeural.h` / `RedeNeural.cpp` | Neural network: neurons, layers, forward pass, weight access |
| `Player.h` / `Player.cpp` | Player movement, input, collisions and raycast sensors |
| `Ball.h` / `Ball.cpp` | Ball physics, wall and goalpost collisions, goal detection |
| `Field.h` / `Field.cpp` | Field geometry and rendering |
| `Physics.h` / `Physics.cpp` | Circle collision helpers, random number helpers, 16 ray directions |
| `Arena.h` / `Arena.cpp` | Earlier textured arena, replaced by `Field` and currently unused (expects `Textures/campo.png`) |

## Roadmap

These are the next steps this codebase is set up for:

- [ ] Feed the 16 raycast sensors (`Player::getRaycast`, currently disabled) into the network as inputs
- [ ] Map the network outputs to player movement and kicking
- [ ] Define a fitness function from in-game events (goals, ball contact, distance to the ball)
- [ ] Apply the bias in the forward pass and include it in mutations
- [ ] Run several agents or matches per epoch, with an option to train without rendering
- [ ] Save and load the best network's weights
- [ ] Add a CMake build

## Author

**Lucas Trevizan Pícoli**: [GitHub](https://github.com/Picoleh)
