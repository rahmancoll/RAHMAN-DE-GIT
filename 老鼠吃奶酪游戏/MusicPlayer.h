#pragma once
#include <string>

class MusicPlayer {
public:
	MusicPlayer();
	~MusicPlayer();
	// play bgm in loop asynchronously
	void playLoop(const std::wstring& filename);
	// stop any playing sound
	void stop();
	// play a single sound and block until finished
	void playOnceBlocking(const std::wstring& filename);
};
