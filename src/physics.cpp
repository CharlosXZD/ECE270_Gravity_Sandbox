//  physics.cpp

#include <iostream>
#include <string>
#include <math.h>
#include <time.h>
#include <string>
#include <cstdio>
#include <cstdlib>

using namespace std;
#include "physics.h"


/*
 
 float distance(float x1, float y1, float x2, float y2);
 float mapRange(float v, float a1, float  b1, float a2, float b2);
 void circularOrbit(float r, float angle, float *x, float *y, float  *vx, float *vy);
 void accelerations(int n, float m[], int act[],float x[], float y[], float ax[], float ay[]);
 
 */

//--------------------------------------------------------------

float distance(float x1, float y1, float x2, float y2){
	
	float distance = 0;
	
	distance = sqrt(((x2 - x1) * (x2 - x1)) + ((y2 - y1) * (y2 - y1)));
	
	return (distance);
}

//--------------------------------------------------------------
float mapRange(float v, float a1, float  b1, float a2, float b2){

	float t = (v - a1)/(b1-a1);

	float ret = a2 + t * (b2-a2);

	return(ret);
}

//--------------------------------------------------------------
void circularOrbit(float r, float angle, float *x, float *y, float  *vx, float *vy){
	
	float v = sqrt((GRAV * 1)/r);
	
	*x = r * cos(angle);
	*y = r * sin(angle);
	
	*vx = -v * sin(angle);
	*vy = v * cos(angle);
	
	
}

//--------------------------------------------------------------
void accelerations(int n, float m[], int act[],float x[], float y[], float ax[], float ay[]){

	for( int i = 0; i < n; i++){
		
		ax[i] = 0;
		ay[i] = 0;

		if (act[i]== 1){
			for( int j = 0; j < n; j++){
				
				if( j!= i && act[j] == 1){
					
					float dx = x[j] - x[i],  dy = y[j] - y[i];
					float d2 = dx*dx + dy*dy + EPS*EPS;
					float d3 = d2 * sqrt(d2);
					
					ax[i] = ax[i] + GRAV * m[j] * dx / d3;
		 			ay[i] = ay[i] + GRAV * m[j] * dy / d3;
					
				}
				
				
				
			}
			
			
		}
	}
}
