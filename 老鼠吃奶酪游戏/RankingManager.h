#pragma once
#include <string>
#include <vector>

struct RankRecord {
	std::string name;
	int score;
	int level; // 通关到第几关
	std::string date; // simple string
};

class RankingManager {
public:
	RankingManager(const std::string& path = "ranking.txt");
	void load();
	void save();
	void addRecord(const std::string& name, int score, int level);
	std::vector<RankRecord> getTop(int n) const;
private:
	std::string filePath;
	std::vector<RankRecord> records;
};
