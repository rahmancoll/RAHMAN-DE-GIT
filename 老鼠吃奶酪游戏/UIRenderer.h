#pragma once
#include <vector>
#include "RankingManager.h"

class UIRender {
public:
	void drawstatue(int score, int lives, int level);
	void drawGameOver(int finalScore);
	void drawWin(int finalScore);
	void drawRanking(const std::vector<RankRecord>& top);
};