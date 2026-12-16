//  body.cpp


#include <iostream>
#include <string>
#include <math.h>
#include <time.h>
#include <string>
#include <cstdio>
#include <cstdlib>

using namespace std;
#include "body.h"

/*
 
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
	 
*/

body::body(){

	name = "";
	mass = 0;
	mass0 = 0;
	r0 = 0 ;
	x = 0;
	y = 0;
	vx = 0;
	vy = 0;
	active = 0;
	trailCount = 0;
	
	for( int i = 0; i < TRAIL_MAX; i++){
	
		trailX[i] = 0;
		trailY[i] = 0;
	}
	
}

void  body:: addTrailPoint(){
	
	if (trailCount == TRAIL_MAX){
		
		for(int i = 0; i < TRAIL_MAX - 1; i++){

			trailX[i] = trailX[i+1];  
			trailY[i] = trailY[i+1]; 

			
		}

		trailCount = trailCount - 1;
		
	}

	trailX[trailCount] = x;  
	trailY[trailCount] = y;
   	trailCount = trailCount + 1; 
	
	
	
}
