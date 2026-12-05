#include "UIRenderer.h"
#include "Config.h"
#include <graphics.h>
#include <tchar.h>
#include< cstdio> 
#include<windows.h>
#include "RankingManager.h"
#include <vector>
#include <string>

// helper: output wstring or narrow depending on UNICODE
static void outtextxy_auto(int x, int y, const std::wstring& ws) {
#ifdef UNICODE
	outtextxy(x, y, ws.c_str());
#else
	// convert to multibyte
	int sz = WideCharToMultiByte(CP_ACP, 0, ws.c_str(), -1, NULL, 0, NULL, NULL);
	if (sz > 0) {
		std::string s(sz - 1, '\0');
		WideCharToMultiByte(CP_ACP, 0, ws.c_str(), -1, &s[0], sz, NULL, NULL);
		outtextxy(x, y, s.c_str());
	}
#endif
}
void  UIRender::drawstatue(int score, int lives, int level) {

	// 重绘状态栏背景
	setfillcolor(BLUE);
	fillrectangle(0, 0, WINDOW_WIDTH, MAP_OFFSET_Y);

	// 设置文字样式
	settextcolor(WHITE);
	settextstyle(22, 0, "黑体");
	setbkmode(TRANSPARENT);

	TCHAR buf[64] = { 0 };
	
	
	_stprintf_s(buf, _T("生命: %d"), lives);
	outtextxy(WINDOW_WIDTH - 130, 20, buf);
	// 分数
	_stprintf_s(buf, _T("分数: %d"), score);
	outtextxy(MAP_OFFSET_X, 20, buf);

	
	// 关卡
	_stprintf_s(buf, _T("等级: %d"), level);
	outtextxy(WINDOW_WIDTH /2-50, 20, buf);

	
}

void UIRender::drawRanking(const std::vector<RankRecord>& top) {
	// Draw a centered ranking panel
	int panelW = 760; // panel width
	int panelH = 420; // panel height
	int x0 = (WINDOW_WIDTH - panelW) / 2;
	int y0 = MAP_OFFSET_Y + 90;
	setfillcolor(RGB(28, 28, 36));
	fillrectangle(x0, y0, x0 + panelW, y0 + panelH);
	// panel border
	setlinecolor(RGB(100, 100, 110));
	rectangle(x0, y0, x0 + panelW, y0 + panelH);

	// Title
	settextstyle(28, 0, _T("SimSun"));
	settextcolor(COLOR_TEXT);
	outtextxy(x0 + 20, y0 + 12, _T("排行榜"));

	// Entries
	settextstyle(20, 0, _T("微软雅黑"));
	for (size_t i = 0; i < top.size() && i < 10; ++i) {
		std::wstring nameW(top[i].name.begin(), top[i].name.end());
		std::wstring dateW(top[i].date.begin(), top[i].date.end());
		std::wstring line = std::to_wstring((int)(i+1)) + L". " + nameW + L"  "
			+ std::to_wstring(top[i].score) + L"pts  "
			+ L"L" + std::to_wstring(top[i].level) + L"  " + dateW;
		outtextxy_auto(x0 + 30, y0 + 56 + (int)i * 34, line);
	}
}
void UIRender::drawGameOver(int finalScore) {
	// 黑色遮罩盖住整个游戏画面
	setfillcolor(RGB(0, 0, 0));
	fillrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

	settextcolor(COLOR_TRAP);
	settextstyle(60, 0, _T("微软雅黑"));
	setbkmode(TRANSPARENT);
	outtextxy(WINDOW_WIDTH / 2 - 130, WINDOW_HEIGHT / 2 - 90, _T("菜，就多练。"));

	settextcolor(COLOR_TEXT);
	settextstyle(30, 0, _T("微软雅黑"));
	TCHAR buf[64];
	_stprintf_s(buf, _T("最终得分: %d"), finalScore);
	outtextxy(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2, buf);

	settextstyle(20, 0, _T("微软雅黑"));
	outtextxy(WINDOW_WIDTH / 2 - 110, WINDOW_HEIGHT / 2 + 70, _T("按任意键关闭窗口……"));
}
void UIRender::drawWin(int finalScore) {
	setfillcolor(RGB(0, 0, 0));
	fillrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

	settextcolor(COLOR_CHEESE);
	settextstyle(60, 0, _T("微软雅黑"));
	setbkmode(TRANSPARENT);
	outtextxy(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 - 90, _T("New Bee！"));

	settextcolor(COLOR_TEXT);
	settextstyle(30, 0, _T("微软雅黑"));
	TCHAR buf[64];
	_stprintf_s(buf, _T("最终得分: %d"), finalScore);
	outtextxy(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2, buf);

	settextstyle(20, 0, _T("微软雅黑"));
	outtextxy(WINDOW_WIDTH / 2 - 110, WINDOW_HEIGHT / 2 + 70, _T("按任意键关闭窗口……"));
}