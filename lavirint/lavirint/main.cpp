#include <iostream>
#include <string>
#include "maze.hpp" 

int main() {

    std::string inputWidth, inputHeight, inputN, quitGame;
	unsigned int width, height, n;

	while (true) {
        srand(static_cast<unsigned int>(time(nullptr)));  // Seed the random number generator

        std::cout << "Enter width (min 15): ";
        std::getline(std::cin, inputWidth);

        if (inputWidth.find('-') != std::string::npos) {
            std::cout << "Invalid input! Negative numbers are not allowed." << std::endl;
			continue;
        }

        std::cout << "Enter height (min 15): ";
        std::getline(std::cin, inputHeight);

        if (inputHeight.find('-') != std::string::npos) {
            std::cout << "Invalid input! Negative numbers are not allowed." << std::endl;
			continue;
        }

        std::cout << "Enter number of abilities (min 4): ";
        std::getline(std::cin, inputN);

        if (inputN.find('-') != std::string::npos) {
            std::cout << "Invalid input! Negative numbers are not allowed." << std::endl;
			continue;
        }

        try {

            width = std::stoul(inputWidth); 
            height = std::stoul(inputHeight);
            n = std::stoul(inputN);

			if (width < 15 || height < 15 || n < 4) {
				std::cout << "Invalid input! Please enter a valid positive number." << std::endl;
				continue;
			}

            Maze maze(width, height);
            maze.createAbility(n);
            std::cout << maze;
            maze.moveRobot();

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Quit?(y/n): ";
            std::getline(std::cin, quitGame);

            if (quitGame == "y" || quitGame == "Y") {
                std::cout << "Exiting the game. Goodbye!" << std::endl;
                break;
            }

        }
        catch (const std::invalid_argument& e) {
            std::cout << "Invalid input! Please enter a valid positive number." << std::endl;
        }
        catch (const std::out_of_range& e) {
            std::cout << "The number is too large!" << std::endl;
        }
	}

    
}
