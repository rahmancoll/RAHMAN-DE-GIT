#include "MusicPlayer.h"
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#include <filesystem>
#include <iostream>

MusicPlayer::MusicPlayer() {}
MusicPlayer::~MusicPlayer() { stop(); }

void MusicPlayer::playLoop(const std::wstring& filename) {
	// Resolve file: try given path, then exe directory
	std::wstring path = filename;
	if (!std::filesystem::exists(path)) {
		wchar_t modpath[MAX_PATH];
		GetModuleFileNameW(NULL, modpath, MAX_PATH);
		std::wstring dir = modpath;
		auto pos = dir.find_last_of(L"\\/");
		if (pos != std::wstring::npos) dir = dir.substr(0, pos);
		std::wstring candidate = dir + L"\\" + filename;
		if (std::filesystem::exists(candidate)) path = candidate;
	}
	if (!std::filesystem::exists(path)) {
		std::wcerr << L"Music file not found: " << filename << L"\n";
		return;
	}
	// Play asynchronously and loop
	BOOL ok = PlaySoundW(path.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
	if (!ok) std::wcerr << L"PlaySound failed for " << path << L"\n";
}

void MusicPlayer::stop() {
	PlaySoundW(NULL, NULL, 0);
}

void MusicPlayer::playOnceBlocking(const std::wstring& filename) {
	std::wstring path = filename;
	if (!std::filesystem::exists(path)) {
		wchar_t modpath[MAX_PATH];
		GetModuleFileNameW(NULL, modpath, MAX_PATH);
		std::wstring dir = modpath;
		auto pos = dir.find_last_of(L"\\/");
		if (pos != std::wstring::npos) dir = dir.substr(0, pos);
		std::wstring candidate = dir + L"\\" + filename;
		if (std::filesystem::exists(candidate)) path = candidate;
	}
	if (!std::filesystem::exists(path)) {
		std::wcerr << L"Music file not found: " << filename << L"\n";
		return;
	}
	// Play synchronously (blocks until finished)
	BOOL ok = PlaySoundW(path.c_str(), NULL, SND_FILENAME | SND_SYNC);
	if (!ok) std::wcerr << L"PlaySound failed for " << path << L"\n";
}
