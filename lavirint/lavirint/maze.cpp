#include<iostream>
#include<random>
#include<vector>
#include <utility>
#include <stack>
#include "maze.hpp"

using namespace std;

Maze::Maze(unsigned int width, unsigned int height) : width(width), height(height) {
	maze = vector<vector<Cell*>>(height, vector<Cell*>(width));
	generateMaze();
}

Maze::~Maze()
{
	for (unsigned int i = 0; i < height; ++i) {
		for (unsigned int j = 0; j < width; ++j) {
			delete maze[i][j];
		}
	}
}

bool Maze::inBounds(const Coordinate coordinate) const {
	return coordinate.y < height && coordinate.x < width;
}

Cell* Maze::getCell(Coordinate coordinate) const {
	if (inBounds(coordinate)) {
		return maze[coordinate.y][coordinate.x];
	}
	return nullptr;
}

std::ostream& operator<<(std::ostream& os, const Maze& maze) {
	for (unsigned int i = 0; i < maze.height; ++i) {
		for (unsigned int j = 0; j < maze.width; ++j) {
			os << maze.maze[i][j]->stringify() << " ";
		}
		os << std::endl;
	}
	return os;
}

Coordinate Maze::createEntrance()
{
	unsigned int x = 1 + rand() % (width - 2);
	setCell({x, 0}, new Entrance());
	return {x, 0};
}

Coordinate Maze::createExit()
{
	const unsigned int x = 1 + rand() % (width - 2);
	setCell({x, height - 1}, new Exit());
	return {x, height - 1};
}

void Maze::createMinotaur()
{
	unsigned int x, y;
	do {
		x = 1 + rand() % (width - 2);
		y = 1 + rand() % (height - 2);
	} while (typeid(*maze[y][x]) != typeid(Path));
	setCell({x, y}, new Minotaur());
}

void Maze::createRobot(unsigned int x)
{
	setCell({x, 1}, new Robot());
}

void Maze::moveRobot()
{
	GameStats stats = GameStats();
	char c;
	unsigned int x = 0, y = 1;
	Coordinate oldCoordinate{};

	for (unsigned int i = 0; i < width; i++) {
		if (typeid(*maze[y][i]) == typeid(Robot)) {
			x = i;
			oldCoordinate = {x, y};
			break;
		}
	}

	while (true) {
		cout << "Turns: " << stats.turns << endl;
		cout << "a, w, s, d: ";
		cin >> c;

		if (c == 'q') {
			break;
		}

		Coordinate coordinate{};
		switch (c) {
			case 'a':
				coordinate = {x - 1, y};
				break;
			case 'd':
				coordinate = {x + 1, y};
				break;
			case 'w':
				coordinate = {x, y - 1};
				break;
			case 's':
				coordinate = {x, y + 1};
				break;
			default:
				continue;
		}

		if (!inBounds(coordinate)) {
			cout << "Invalid move!" << endl;
			continue;
		}

		Cell* targetCell = getCell(coordinate);
		if (typeid(*targetCell) == typeid(Wall)) {
			if (stats.hammerDuration <= 0) {
				cout << "Invalid move!" << endl;
				continue;
			}
			else {
				stats.hammerDuration = 0;
			}
		}

		if (!gameStatus(coordinate, stats)) {
			cout << "Invalid move!" << endl;
			continue;
		}

		setCell(oldCoordinate, new Path());
		setCell(coordinate, new Robot());
		x = coordinate.x;
		y = coordinate.y;
		oldCoordinate = coordinate;

		moveMinotaur(stats);
		system("cls");

		if (stats.fogOfWarDuration > 0) {
			printMaze3x3(x, y);
		}
		else {
			cout << *this << endl;
		}

		getCell(coordinate)->currentAbility(stats);
		getCell(coordinate)->enter(stats);
		if (stats.playerWon || stats.gameOver) {
			cout << "Game over!" << endl;
			break;
		}
	}
}

bool Maze::gameStatus(const Coordinate coordinate, GameStats& stats)
{
	const Cell *cell = getCell(coordinate);

	if (typeid(*cell) == typeid(Entrance)) {
		cout << "ENTRANCE; invalid move!" << endl;
		return false;
	}
	if (typeid(*cell) == typeid(Minotaur)) {
		if (stats.shieldDuration > 0) {
			cout << "You have a shield, you are still alive" << endl;
			return false;
		}
		if (stats.swordDuration > 0) {
			cout << "You destroyed the MINOTAUR with a sword!" << endl;
		}
		else {
			stats.gameOver = true;
			cout << "Game Over!" << endl;
			exit(0);
		}
	}
	else if (typeid(*cell) == typeid(Exit)) {
		stats.playerWon = true;
		cout << "You won!" << endl;
		exit(0);
	}
	useAbility(coordinate.x, coordinate.y, stats);
	return true;
}


void grantAbilityByIndex(int k, GameStats& stats) {
	string ability = "none";
	switch (k) {
	case 0:
		ability = "SWORD";
		stats.swordDuration = 4;
		break;
	case 1:
		ability = "SHIELD";
		stats.shieldDuration = 4;
		break;
	case 2:
		ability = "FOG";
		stats.fogOfWarDuration = 3;
		break;
	case 3:
		ability = "HAMMER";
		stats.hammerDuration = 4;
		break;
	default:
		break;
	}

	cout << "You found a " + ability + " (3 moves remaining)" << endl;
}

void Maze::useAbility(unsigned int x, unsigned int y, GameStats& stats)
{
	if (typeid(*maze[y][x]) == typeid(Mystery)) {
		int k = rand() % 4;
		grantAbilityByIndex(k, stats);
	}
}

void Maze::createAbility(const unsigned int n)
{
	unsigned int x, y;

	for (unsigned int i = 0; i < n; ++i) {
		do {
			x = 1 + rand() % (width  - 2);
			y = 1 + rand() % (height - 2);
		} while (typeid(*maze[y][x]) != typeid(Path));

		setCell({x, y}, new Mystery());
	}
}
//
//void Maze::useAbility(unsigned int x, unsigned int y, GameStats& stats)
//{
//	if (typeid(*maze[y][x]) == typeid(Sword)) {
//		maze[y][x]->enter(stats);
//		cout << "You have a sword!" << endl;
//	}
//	else if (typeid(*maze[y][x]) == typeid(FogOfWar)) {
//		maze[y][x]->enter(stats);
//		cout << "You have a fog of war!" << endl;
//	}
//	else if (typeid(*maze[y][x]) == typeid(Shield)) {
//		maze[y][x]->enter(stats);
//		cout << "You have a shield!" << endl;
//	}
//	else if (typeid(*maze[y][x]) == typeid(Hammer)) {
//		maze[y][x]->enter(stats);
//		cout << "You have a hammer!" << endl;
//	}
//}

void Maze::moveMinotaur(GameStats& stats)
{
	unsigned int minotaur_x = 0, minotaur_y = 0;
	bool found = false;

	for (unsigned int i = 0; i < height && !found; i++) {
		for (unsigned int j = 0; j < width && !found; j++) {
			if (typeid(*maze[i][j]) == typeid(Minotaur)) {
				minotaur_x = j;
				minotaur_y = i;
				found = true;
			}
		}
	}

	if (!found) return;

	const Coordinate minotaurCoordinate = {minotaur_x, minotaur_y};
	const vector<Coordinate> candidateCoordinates = {
		{minotaur_x + 1, minotaur_y},
		{minotaur_x - 1, minotaur_y},
		{minotaur_x, minotaur_y + 1},
		{minotaur_x, minotaur_y - 1}
	};

	vector<Coordinate> validCells;

	for (const Coordinate &coordinate : candidateCoordinates) {
		if (!inBounds(coordinate)) continue;
		Cell *cell = getCell(coordinate);

		if (typeid(*cell) == typeid(Wall) || typeid(*cell) == typeid(Entrance) || typeid(*cell) == typeid(Exit))
			continue;

		if (typeid(*cell) == typeid(Robot)) {
			if (stats.shieldDuration > 0) continue;
			if (stats.swordDuration > 0) {
				stats.minotaurDefeated = true;
				setCell(minotaurCoordinate, new Path());
				return;
			}

			stats.gameOver = true;
			setCell(coordinate, new Minotaur());
			setCell(minotaurCoordinate, new Path());
			return;
		}

		validCells.push_back(coordinate);
	}

	if (validCells.empty()) return;

	const unsigned int randomIndex = rand() % validCells.size();
	setCell(minotaurCoordinate, new Path());
	setCell(validCells[randomIndex], new Minotaur());
}

void Maze::printMaze3x3(unsigned int x, unsigned int y) const {
	for (int i = (int)y - 1; i <= (int)y + 1; ++i) {
		for (int j = (int)x - 1; j <= (int)x + 1; ++j) {
			if (i >= 0 && j >= 0 && inBounds({(unsigned int)j, (unsigned int)i})) {
				cout << maze[i][j]->stringify() << " ";
			} else {
				cout << "  ";
			}
		}
		cout << endl;
	}
	cout << endl;
}

void Maze::createWalls()
{
	for (unsigned int i = 0; i < height; ++i) {
		for (unsigned int j = 0; j < width; ++j) {
			if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
				if (typeid(*maze[i][j]) != typeid(Entrance) && typeid(*maze[i][j]) != typeid(Exit)) {
					setCell({j, i}, new Wall());
				}
			}
		}
	}
}

void Maze::initMaze()
{
	for (unsigned int i = 0; i < height; ++i) {
		for (unsigned int j = 0; j < width; ++j) {
			maze[i][j] = new Wall();
		}
	}
}

int Maze::countAdjacentPaths(const Coordinate coordinate) {
	int count = 0;
	const vector<pair<int, int>> directions = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };

	for (const auto& dir : directions) {
		const Coordinate newCoordinate = {
			coordinate.x + dir.first,
			coordinate.y + dir.second
		};

		if (inBounds(newCoordinate) && typeid(*getCell(newCoordinate)) == typeid(Path)) {
			count++;
		}
	}
	return count;
}

void Maze::generateMaze() {
	initMaze();

	// Create entrance and exit
	const Coordinate entranceCoords = createEntrance();
	const Coordinate exitCoords = createExit();

	// Create robot at entrance
	createRobot(entranceCoords.x);

	// Start maze generation from position below entrance
	Coordinate start = {entranceCoords.x, 1};

	// Create a 2D visited array
	vector<vector<bool>> visited(height, vector<bool>(width, false));

	// Stack for backtracking
	stack<Coordinate> cellStack;

	visited[start.y][start.x] = true;
	cellStack.push(start);

	// Directions: right, down, left, up
	const vector<pair<int, int>> directions = { {2, 0}, {0, 2}, {-2, 0}, {0, -2} };

	while (!cellStack.empty()) {
		Coordinate current = cellStack.top();

		// Get unvisited neighbors
		vector<Coordinate> neighbors;
		for (const auto& dir : directions) {
			Coordinate neighbor = {
				current.x + dir.first,
				current.y + dir.second
			};

			// Check if neighbor is within bounds (leaving space for walls)
			if (neighbor.x > 0 && neighbor.x < width - 1 &&
				neighbor.y > 0 && neighbor.y < height - 1 &&
				!visited[neighbor.y][neighbor.x]) {
				neighbors.push_back(neighbor);
			}
		}

		if (!neighbors.empty()) {
			// Choose random unvisited neighbor
			Coordinate chosen = neighbors[rand() % neighbors.size()];

			// Mark chosen cell as visited
			visited[chosen.y][chosen.x] = true;

			// Create path to chosen cell
			setCell(chosen, new Path());

			// Create path in the wall between current and chosen
			const Coordinate between = {
				current.x + static_cast<int>(chosen.x - current.x) / 2,
				current.y + static_cast<int>(chosen.y - current.y) / 2
			};
			setCell(between, new Path());

			// Push chosen cell to stack
			cellStack.push(chosen);
		} else {
			// Backtrack
			cellStack.pop();
		}
	}

	// Ensure path to exit
	if (typeid(*maze[height - 2][exitCoords.x]) != typeid(Path)) {
		setCell({exitCoords.x, height - 2}, new Path());
	}

	// Create minotaur and abilities
	createMinotaur();
}

Cell* Maze::getCell(const Coordinate coordinate) {
	return maze[coordinate.y][coordinate.x];
}

void Maze::setCell(const Coordinate coordinate, Cell* cell) {
	delete maze[coordinate.y][coordinate.x];
	maze[coordinate.y][coordinate.x] = cell;
}