#include<iostream>
#include<string>
#include "cell.hpp"
using namespace std;

bool Cell::canBeEntered() {
    return true;
}

void Cell::enter(GameStats& stats) {
    stats.turns++;
    stats.swordDuration--;
    stats.fogOfWarDuration--;
    stats.shieldDuration--;
    stats.hammerDuration--;
}

void Cell::currentAbility(GameStats& stats) {
    if (stats.swordDuration > 1) {
        std::cout << "You have a sword for " << stats.swordDuration - 1 << " turns." << std::endl;
    }
    if (stats.fogOfWarDuration > 1) {
        std::cout << "You have a fog of war for " << stats.fogOfWarDuration - 1 << " turns." << std::endl;
    }
    if (stats.shieldDuration > 1) {
        std::cout << "You have a shield for " << stats.shieldDuration - 1 << " turns." << std::endl;
    }
    if (stats.hammerDuration > 1) {
        std::cout << "You have a hammer for " << stats.hammerDuration - 1 << " turns." << std::endl;
    }
}


const string Wall::stringify() const {
    return "#";
}

bool Wall::canBeEntered() {
    return false;
}

const string Robot::stringify() const {
    return "\033[33mR\033[0m";
}

const string Path::stringify() const {
    return " ";
}

const string Minotaur::stringify() const {
    return "\033[31mM\033[0m";
}

const string Exit::stringify() const {
    return "I";
}

const string Entrance::stringify() const {
    return "U";
}

bool Entrance::canBeEntered() {
    return false;
}

void Sword::enter(GameStats& stats) {
    stats.swordDuration = 4;
}

void FogOfWar::enter(GameStats& stats) {
    stats.fogOfWarDuration = 4;
}

void Shield::enter(GameStats& stats) {
    stats.shieldDuration = 4;
}

void Hammer::enter(GameStats& stats) {
    stats.hammerDuration = 4;
}

const string Mystery::stringify() const {
	return "\033[35mP\033[0m";
}

void Mystery::enter(GameStats&) {}