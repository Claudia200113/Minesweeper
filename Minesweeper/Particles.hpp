#pragma once
#include "raylib.h"

struct Particle{
	Vector2 pos;
	Vector2 velocity;
	float radius;
	Color color;
	float lifeTime;
	bool isAlive;
};

struct CircularBuffer {
	int head;
	int tail;
	Particle* buffer;
};