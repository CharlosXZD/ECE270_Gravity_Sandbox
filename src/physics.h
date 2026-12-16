//  physics.h
#pragma once

#define GRAV 39.478418f
#define EPS 0.0001f

		float mapRange(float v, float a1, float  b1, float a2, float b2);
		float distance(float x1, float y1, float x2, float y2);
		void circularOrbit(float r, float angle, float *x, float *y, float  *vx, float *vy);
		void accelerations(int n, float m[], int act[],float x[], float y[], float ax[], float ay[]);
