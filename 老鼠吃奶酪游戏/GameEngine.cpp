#include "GameEngine.h"
#include <graphics.h>
#include <conio.h>
#include <windows.h>
#include "Config.h"
#include <iostream>
#include <string>
#include <ctime>
#include "MusicPlayer.h"
#include "RankingManager.h"
using namespace std;

GameEngine::GameEngine(): showShortest(false), score(0), level(1), mapGen(1), mouse(nullptr), isGameOver(false), manualExit(false) {
}

GameEngine::GameEngine(int diff): showShortest(false), score(0), level(1), mapGen(diff), mouse(nullptr), isGameOver(false), manualExit(false) {
}

// 宽字符输出辅助（兼容 UNICODE / 非 UNICODE 工程）
static void outtextxyW(int x, int y, const std::wstring& ws) {
#ifdef UNICODE
	outtextxy(x, y, ws.c_str());
#else
	int sz = WideCharToMultiByte(CP_ACP, 0, ws.c_str(), -1, NULL, 0, NULL, NULL);
	if (sz > 0) {
		std::string s(sz - 1, '\0');
		WideCharToMultiByte(CP_ACP, 0, ws.c_str(), -1, &s[0], sz, NULL, NULL);
		outtextxy(x, y, s.c_str());
	}
#endif
}

// 音乐播放器实例（每个游戏引擎持有）
static MusicPlayer g_music;

GameEngine::~GameEngine() {
	if (mouse) {
		delete mouse;
		mouse = nullptr;
	}
}

void GameEngine::parseMapToObjects() {
	cheese.clear();
	obstacle.clear();
	trap.clear();

	auto& grid = mapGen.getGrid();
	for (int y = 0; y < (int)grid.size(); ++y) {
		for (int x = 0; x < (int)grid[y].size(); ++x) {
			char ch = grid[y][x];
			Point p{ x, y };
			switch (ch) {
			case 'M':
				if (!mouse) mouse = new Mouse(p);
				break;
			case '@':
				cheese.emplace_back(p);
				break;
			case '#':
				obstacle.emplace_back(p);
				break;
			case '*':
				trap.emplace_back(p);
				break;
			default:
				break;
			}
		}
	}

	cout << "parseMapToObjects: rows=" << grid.size();
	if (!grid.empty()) cout << " cols=" << grid[0].size();
	cout << " mouse=" << (mouse ? "ok" : "null")
		 << " cheese=" << cheese.size()
		 << " obstacle=" << obstacle.size()
		 << " trap=" << trap.size() << endl;
}

void GameEngine::run() {
	srand((unsigned)time(NULL));
	score = 0;
	level = 1;
	// 让玩家选择难度：1-简单 2-普通 3-困难
	int chosenDiff = 1;
	cout << "Select difficulty (1-Easy 2-Normal 3-Hard) [default 1]: ";
	if (cin >> chosenDiff) {
		if (chosenDiff < 1) chosenDiff = 1;
		if (chosenDiff > 3) chosenDiff = 3;
	} else {
		// 如果输入失败，清理流并使用默认
		cin.clear();
		std::string dummy;
		std::getline(cin, dummy);
		chosenDiff = 1;
	}
	mapGen.setDifficulty(chosenDiff);
	cout << "Difficulty set to " << chosenDiff << ". Generating map..." << endl;
	mapGen.generate();

	initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
	setbkcolor(COLOR_BG);
	cleardevice();

	parseMapToObjects();

	// 启动背景音乐（循环播放）
	g_music.playLoop(L"bgm1.wav");

	isGameOver = false;
	manualExit = false;

	while (!isGameOver) {
		handleInput();
		update();
		render();
		Sleep(45);
	}

	// 停止背景音乐
	g_music.stop();
	// 非手动退出才显示结局界面（死亡/正常结束）；手动退出直接进入排行榜
	if (!manualExit) {
		BeginBatchDraw();
		cleardevice();
		bool playerLost = (mouse != nullptr && mouse->getlives() <= 0);
		if (playerLost) ui.drawGameOver(score); else ui.drawWin(score);
		EndBatchDraw();
		// 播放对应结局音效（阻塞直到播放完）
		if (playerLost) {
			g_music.playOnceBlocking(L"bgm3.wav"); // 失败音
		} else {
			g_music.playOnceBlocking(L"bgm2.wav"); // 胜利音
		}
	}

	// 生成并显示排行榜
	{
		RankingManager rm;
		rm.load();
		auto existing = rm.getTop(1000);
		int idx = (int)existing.size() + 1;
		char buf[16];
		sprintf_s(buf, "Player%03d", idx);
		std::string autoName(buf);
		rm.addRecord(autoName, score, level);
		rm.save();

		// 绘制独立排行榜界面
		while (true) {
			BeginBatchDraw();
			cleardevice();
			// 背景
			setfillcolor(RGB(20, 20, 30));
			fillrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
			// 标题
			settextcolor(COLOR_TEXT);
			settextstyle(36, 0, _T("微软雅黑"));
			outtextxy(WINDOW_WIDTH / 2 - 150, 40, _T("Rankings"));
			// 本次成绩：总分 + 通关到第几关
			{
				std::wstring statW = L"Your Score: " + std::to_wstring(score)
					+ L"    Level Reached: " + std::to_wstring(level);
				settextstyle(24, 0, _T("微软雅黑"));
				settextcolor(COLOR_CHEESE);
				outtextxyW(WINDOW_WIDTH / 2 - 200, 95, statW);
				settextcolor(COLOR_TEXT);
			}
			// draw ranking panel
			auto top = rm.getTop(10);
			ui.drawRanking(top);
			// saved label
			std::wstring nameW(autoName.begin(), autoName.end());
			std::wstring show = L"Saved as: " + nameW;
			settextstyle(22, 0, _T("微软雅黑"));
#ifdef UNICODE
			outtextxy(MAP_OFFSET_X + 20, WINDOW_HEIGHT - 80, show.c_str());
#else
			int szz = WideCharToMultiByte(CP_ACP, 0, show.c_str(), -1, NULL, 0, NULL, NULL);
			if (szz > 0) {
				std::string ds(szz - 1, '\0');
				WideCharToMultiByte(CP_ACP, 0, show.c_str(), -1, &ds[0], szz, NULL, NULL);
				outtextxy(MAP_OFFSET_X + 20, WINDOW_HEIGHT - 80, ds.c_str());
			}
#endif
			EndBatchDraw();

			// 等待 Esc 或鼠标点击关闭
			if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) break;
			if (MouseHit()) {
				MOUSEMSG mm = GetMouseMsg();
				if (mm.uMsg == WM_LBUTTONDOWN) break;
			}
			Sleep(50);
		}
	}

	delete mouse; mouse = nullptr;
	closegraph();
}

void GameEngine::render() {
	BeginBatchDraw();
	cleardevice();

	if (mouse) mouse->draw();
	for (auto& c : cheese) c.draw();
	for (auto& o : obstacle) o.draw();
	for (auto& t : trap) t.draw();

	ui.drawstatue(score, mouse ? mouse->getlives() : 0, level);
	path.drawHistory();

	// 最短路径显示（按 Q 切换）
	if (showShortest && mouse != nullptr) {
		auto shortest = path.getFullPath(mouse->getPos().x,
											 mouse->getPos().y,
											 mapGen.getGrid(),
											 cheese);
		// 以小点在格子中心显示最短路径，并绘制白色描边提高对比度
		setfillcolor(COLOR_SHORTEST);
		setlinecolor(RGB(255,255,255));
		for (const auto& p : shortest) {
			int px = gridToPixelX(p.x) + BLOCK_SIZE / 2;
			int py = gridToPixelY(p.y) + BLOCK_SIZE / 2;
			// 小半径以免覆盖地图细节
			const int r = 5;
			fillcircle(px, py, r);
			// 白色描边
			setlinecolor(RGB(255,255,255));
			circle(px, py, r);
		}
	}

	// 如果游戏已结束，显示结束/胜利界面（保持在屏幕上直到用户关闭）
	if (isGameOver) {
		if (mouse != nullptr && mouse->getlives() <= 0) {
			ui.drawGameOver(score);
		} else {
			ui.drawWin(score);
		}
	}

	EndBatchDraw();
}

void GameEngine::handleInput() {
	if (!mouse) return;
	// 切换最短路径显示
	if (GetAsyncKeyState('Q') & 0x8000) {
		showShortest = !showShortest;
		Sleep(120); // 防抖
	}
	// 手动退出（Esc）：结束本次游戏，进入排行榜
	if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
		isGameOver = true;
		manualExit = true;
		Sleep(120); // 防抖
	}
	Point newPos = mouse->getPos();
	bool moved = false;

	if ((GetAsyncKeyState('W') & 0x8000) || (GetAsyncKeyState(VK_UP) & 0x8000)) { newPos.y -= 1; moved = true; }
	if ((GetAsyncKeyState('S') & 0x8000) || (GetAsyncKeyState(VK_DOWN) & 0x8000)) { newPos.y += 1; moved = true; }
	if ((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000)) { newPos.x -= 1; moved = true; }
	if ((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) { newPos.x += 1; moved = true; }

	if (moved && canMove(newPos)) {
		mouse->setPos(newPos);
		path.addPoint(newPos.x, newPos.y);
	}
}

void GameEngine::checkGameover()
{
	// 输了：生命归零 → 直接结束游戏
	if (mouse->getlives() <= 0) {
		isGameOver = true;
		return;
	}

	// 判断是不是所有奶酪都吃完了
	bool allEaten = true;
	for (auto& c : cheese) {
		if (!c.iscollected()) {
			allEaten = false;
			break;
		}
	}

	// 赢了：奶酪全吃完 → 进下一关，不结束游戏（分数累计到总分）
	if (allEaten) {
		level++;                  // 关卡数+1
		mapGen.generate();        // 重新生成地图（难度不变）
		parseMapToObjects();      // 所有物体全部重置：老鼠、奶酪、墙、陷阱全刷新
		mouse->setPos(mapGen.getMouseStart()); // 老鼠回到新地图的出生点
	}
}


void GameEngine::update() {
	// remove per-frame console logging to avoid slowdowns /闪烁
	(void)0;
	checkEatCheese();
	checkTrap();
	checkGameover();
}

void GameEngine::checkTrap() {
	if (!mouse) return;
	Point mPos = mouse->getPos();
	for (auto& t : trap) {
		if (t.getPos() == mPos) {
			mouse->loselife();
			mouse->setPos(mapGen.getMouseStart());
			break;
		}
	}
}

void GameEngine::checkEatCheese() {
	if (!mouse) return;
	Point mPos = mouse->getPos();
	for (auto& c : cheese) {
		if (!c.iscollected() && c.getPos() == mPos) {
			c.setcollected(true);
			score += c.getvalue();
			break;
		}
	}
}

bool GameEngine::canMove(Point p) {
	auto& grid = mapGen.getGrid();
	if (p.x < 0 || p.y < 0) return false;
	if (grid.empty() || grid[0].empty()) return false;
	if (p.y >= (int)grid.size() || p.x >= (int)grid[0].size()) return false;
	return grid[p.y][p.x] != '#';
}
