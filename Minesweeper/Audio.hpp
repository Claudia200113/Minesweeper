#pragma once
#include <array>
#include "raylib.h"

class Audio{
public:
	enum soundID {Reveal, Flag, Explosion, Win, Count };
	void loadSounds();
	void unloadSounds();
	static void playSound(soundID id);
	static void startBackGroundMusic();
	void updateBackGroundMusic();
	static inline Music BGMusic;

private:

	static inline std::array<Sound, soundID::Count> sounds{};
};