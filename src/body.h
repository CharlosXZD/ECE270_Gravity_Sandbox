//  body.h

#pragma once
#include <iostream>
#include <string>
#include <math.h>
#include <time.h>
#include <string>
#include <cstdio>
#include <cstdlib>
#define TRAIL_MAX 400 

using namespace std;


class body{
	public:
	
		string name;
		float mass;
		float mass0;
		float r0;
		float x, y;
		float vx, vy;
		int active;
		float trailX[TRAIL_MAX];
		float trailY[TRAIL_MAX];
		int trailCount;
	
	body();
	void addTrailPoint();
}; 
