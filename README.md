# Oasencrawler

A C++ text-based game where a character navigates a board and fights enemies.

## Features

- Grid-based movement
- Turn-based combat
- Character with health and attack
- Enemy AI with different behaviors
- Win/loss conditions

## Build

g++ -std=c++11 board.cpp character.cpp enemy.cpp main.cpp -o oasencrawler

## Run

./oasencrawler

## Project Structure

- board.cpp/h - Game board and movement
- character.cpp/h - Player character stats and actions
- enemy.cpp/h - Enemy classes and behavior
- main.cpp - Game loop and UI

## License

MIT
