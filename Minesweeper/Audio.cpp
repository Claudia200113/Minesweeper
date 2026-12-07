#include "Audio.hpp"
#include "raylib.h"
#include <iostream>
#include <array>

void Audio::loadSounds() {
	sounds[soundID::Flag] = LoadSound("../audio/s_flag.wav");
	sounds[soundID::Reveal] = LoadSound("../audio/s_reveal.mp3");
	sounds[soundID::Explosion] = LoadSound("../audio/s_lost.mp3");
	sounds[soundID::Win] = LoadSound("../audio/s_won.mp3");
	Audio::BGMusic = LoadMusicStream("../audio/s_bgMusic.mp3");
	Audio::BGMusic.looping = true;
	PlayMusicStream(Audio::BGMusic);
}

void Audio::unloadSounds() {
	for (Sound& s : sounds) {
		UnloadSound(s);
	}

	UnloadMusicStream(BGMusic);
}

void Audio::startBackGroundMusic() {
	Audio::BGMusic.looping = true;
	PlayMusicStream(Audio::BGMusic);
}

void Audio::updateBackGroundMusic() {
	UpdateMusicStream(Audio::BGMusic);
}

void Audio::playSound(soundID id) {
	PlaySound(sounds[id]);
}