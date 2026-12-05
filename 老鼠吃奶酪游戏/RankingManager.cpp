#include "RankingManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>

RankingManager::RankingManager(const std::string& path) : filePath(path) {}

void RankingManager::load() {
	records.clear();
	std::ifstream fin(filePath);
	if (!fin.is_open()) return;
	std::string line;
	while (std::getline(fin, line)) {
		if (line.empty()) continue;
		// 按逗号拆分成多个字段，兼容新旧格式
		std::istringstream iss(line);
		std::vector<std::string> parts;
		std::string token;
		while (std::getline(iss, token, ',')) parts.push_back(token);
		if (parts.size() < 2) continue;
		RankRecord r;
		r.name = parts[0];
		try { r.score = std::stoi(parts[1]); } catch (...) { r.score = 0; }
		if (parts.size() >= 3) {
			try { r.level = std::stoi(parts[2]); } catch (...) { r.level = 1; }
		} else {
			r.level = 1; // 旧格式没有关卡字段
		}
		r.date = (parts.size() >= 4) ? parts[3] : (parts.size() >= 3 ? parts[2] : "");
		records.push_back(r);
	}
}

void RankingManager::save() {
	std::ofstream fout(filePath, std::ofstream::trunc);
	if (!fout.is_open()) return;
	for (const auto& r : records) {
		fout << r.name << "," << r.score << "," << r.level << "," << r.date << "\n";
	}
}

void RankingManager::addRecord(const std::string& name, int score, int level) {
	// get current date
	std::time_t t = std::time(nullptr);
	char buf[64];
	std::tm tm;
#ifdef _MSC_VER
	localtime_s(&tm, &t);
#else
	tm = *std::localtime(&t);
#endif
	std::strftime(buf, sizeof(buf), "%Y-%m-%d", &tm);
	RankRecord r{ name, score, level, std::string(buf) };
	records.push_back(r);
	// sort descending by score
	std::sort(records.begin(), records.end(), [](const RankRecord& a, const RankRecord& b) {
		return a.score > b.score;
	});
	// keep top 100
	if (records.size() > 100) records.resize(100);
}

std::vector<RankRecord> RankingManager::getTop(int n) const {
	std::vector<RankRecord> out;
	for (size_t i = 0; i < records.size() && (int)out.size() < n; ++i) out.push_back(records[i]);
	return out;
}
