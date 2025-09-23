#pragma once
#include<iostream>
#include<vector>
#include "cell.hpp"
#include "Coordinate.h"

class Maze {
	std::vector<std::vector<Cell*>> maze;
	unsigned int width, height;

public:
	Maze(unsigned int width, unsigned int height);
	~Maze();
	unsigned int getWidth() const;
	unsigned int getHeight() const;

	int countAdjacentPaths(Coordinate coordinate);
	Cell* getCell(Coordinate coordinate) const;
	friend std::ostream& operator<<(std::ostream& os, const Maze& maze);
	bool inBounds(Coordinate coordinate) const;
	Coordinate createEntrance();
	Coordinate createExit();
	void createMinotaur();
	void createRobot(unsigned int y);
	void createWalls();
	void initMaze();

	void moveRobot();
	bool gameStatus(Coordinate coordinate, GameStats& stats);
	void createAbility(unsigned int n);
	void useAbility(unsigned int x, unsigned int y, GameStats& stats);
	void moveMinotaur(GameStats& stats);
	void printMaze3x3(unsigned int x, unsigned int y) const;
	void generateMaze();

	Cell* getCell(Coordinate coordinate);
	void setCell(Coordinate coordinate, Cell* cell);
};
