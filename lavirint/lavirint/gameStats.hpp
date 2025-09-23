#pragma once

struct GameStats {
	bool gameOver = false;
	bool playerWon = false;
	int turns = 0;
	int swordDuration = 0;
	int hammerDuration = 0;
	int shieldDuration = 0;
	int fogOfWarDuration = 0;
	bool minotaurDefeated = false;
};
