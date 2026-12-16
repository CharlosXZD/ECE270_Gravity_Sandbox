//  simulation.cpp


#include <iostream>
#include <string>
#include <math.h>
#include <time.h>
#include <string>
#include <cstdio>
#include <cstdlib>

using namespace std;
#include "simulation.h"
#include "physics.h"

/*
body bodies[MAX_BODIES];
int n;
int method;
float time;


simulation();
void addBody(string name, float mass,  float r, float angle);
void setMass(int i, float mass);
void removeBody(int i);
void restoreBody(int i);
void centerOfMass();
void step(float h);
float totalEnergy();
float angularMomentum();
*/

//--------------------------------------------------------------
simulation::simulation(){

	n = 0;
	method = 2;
	time = 0;
	

	
}

//--------------------------------------------------------------
void simulation::addBody(string name, float mass, float r, float angle){
		
	
	if(n < MAX_BODIES){
		bodies[n].name = name;
		bodies[n].mass = mass;
		bodies[n].mass0 = mass;
		bodies[n].active = 1;
		bodies[n].trailCount = 0;
		bodies[n].r0 = r;
		
		if(r == 0){
			bodies[n].x = 0;
			bodies[n].y = 0;
			bodies[n].vx = 0;
			bodies[n].vy = 0;
			
		}
		
		else{
			
			circularOrbit(r, angle, &bodies[n].x, &bodies[n].y, &bodies[n].vx, &bodies[n].vy);
			
		}
		
		n = n + 1;
	}
	
	
	
}

//--------------------------------------------------------------
void simulation:: setMass(int i, float mass){
	
	bodies[i].mass = mass;
	
}

//--------------------------------------------------------------
void simulation:: removeBody(int i){
	
	bodies[i].active = 0; 
	
}

//--------------------------------------------------------------
void simulation:: restoreBody(int i){

	if(bodies[i].active == 0){
	
	float angle = atan2(bodies[i].y, bodies[i].x);
	bodies[i].mass = bodies[i].mass0;
	bodies[i].trailCount = 0;
	bodies[i].active = 1;

	if (bodies[i].r0 == 0){
		
		bodies[i].x = 0; 
		bodies[i].vx = 0; 
		bodies[i].y = 0; 
		bodies[i].vy = 0; 
		
	}

	else circularOrbit(bodies[i].r0, angle, &bodies[i].x, &bodies[i].y, &bodies[i].vx, &bodies[i].vy);; 
	}
}


//--------------------------------------------------------------
void simulation::centerOfMass(){
	
	
	float total = 0;
	float cx = 0;
	float cy = 0;
	float cvx = 0;
	float cvy = 0;
	
	for( int i = 0; i < n; i++){
		
		if(bodies[i].active == 1){

			total = bodies[i].mass +total;
			cx = cx + bodies[i].mass * bodies[i].x; 
			cy = cy + bodies[i].mass * bodies[i].y; 
			cvx = cvx + bodies[i].mass * bodies[i].vx; 
			cvy = cvy + bodies[i].mass * bodies[i].vy; 


		}
	}

	if(total > 0){
		cx = cx / total; 
		cy = cy / total; 
		cvx = cvx / total; 
		cvy = cvy / total;
	}
	 
	for( int i = 0; i < n; i++){
		if(bodies[i].active == 1){
			
			bodies[i].x = bodies[i].x - cx; 
			bodies[i].y = bodies[i].y - cy; 
			bodies[i].vx = bodies[i].vx - cvx; 
			bodies[i].vy = bodies[i].vy - cvy; 
			
		}
		
	}
	

}


//--------------------------------------------------------------
void simulation::step(float h){

	if(method == 1){
		stepEuler(this, h);
		time = h + time; 
		
	}

		if(method == 2){
			stepVerlet(this, h);
			time = h + time; 
		
	}

	if(method == 3){
		stepRK4(this, h);
		time = h + time; 
		
	}
		
}


//--------------------------------------------------------------
float simulation::totalEnergy(){

	float E = 0; 

	for(int i = 0; i < n; i++){

		if(bodies[i].active == 1){
			
			E = E + 0.5 * bodies[i].mass * (bodies[i].vx * bodies[i].vx + bodies[i].vy * bodies[i].vy); 
			
			for(int j = i+1; j < n; j++){
				
				if(bodies[j].active == 1){

					E = E - GRAV * bodies[i].mass * bodies[j].mass / distance(bodies[i].x, bodies[i].y, bodies[j].x, bodies[j].y); 
					
				}
				
			}

			
		}
	}


	return(E); 
}


//--------------------------------------------------------------
float simulation::angularMomentum(){
	
	float L = 0; 

	for (int i = 0; i < n; i++){
		
		if(bodies[i].active == 1){
	
		L = L + bodies[i].mass * (bodies[i].x * bodies[i].vy - bodies[i].y * bodies[i].vx); 

		}
		
	} 
	
	return (L);
}


//--------------------------------------------------------------
void stepEuler(simulation *s, float h){

	float m[MAX_BODIES], x[MAX_BODIES], y[MAX_BODIES], ax[MAX_BODIES], ay[MAX_BODIES]; 
	int act[MAX_BODIES]; 
	
	
	for( int i = 0; i < s -> n; i++){
		
		m[i] = s -> bodies[i].mass; 
		act[i] = s -> bodies[i].active; 
 		x[i] = s -> bodies[i].x; 
		y[i] =  s -> bodies[i].y;
		
	}

	accelerations(s -> n, m, act, x, y, ax, ay); 

	
	
	for( int i = 0; i < s -> n; i++){

		if(s -> bodies[i].active == 1){
			
		s -> bodies[i].x = s -> bodies[i].x + h * s -> bodies[i].vx;       
		s -> bodies[i].y = s -> bodies[i].y + h * s -> bodies[i].vy;
		s -> bodies[i].vx = s -> bodies[i].vx + h * ax[i];
		s -> bodies[i].vy = s -> bodies[i].vy + h * ay[i];

			
		}
	}
	
}


//--------------------------------------------------------------
void stepVerlet(simulation *s, float h){
	
	
	
	float m[MAX_BODIES], x[MAX_BODIES], y[MAX_BODIES], ax[MAX_BODIES], ay[MAX_BODIES];
	int act[MAX_BODIES];
	
	
	for( int i = 0; i < s -> n; i++){
		
		m[i] = s -> bodies[i].mass;
		act[i] = s -> bodies[i].active;
		x[i] = s -> bodies[i].x;
		y[i] =  s -> bodies[i].y;
		
	}
	
	accelerations(s -> n, m, act, x, y, ax, ay);
	
	for( int i = 0; i < s -> n; i++){
		
		if(s -> bodies[i].active == 1){
			
			s -> bodies[i].vx = s -> bodies[i].vx + (h/2) * ax[i];
			s -> bodies[i].vy = s -> bodies[i].vy + (h/2) * ay[i];
			s -> bodies[i].x = s -> bodies[i].x + h * s -> bodies[i].vx;
			s -> bodies[i].y = s -> bodies[i].y + h * s -> bodies[i].vy;
			
			
		}
		
	}
	
	for( int i = 0; i < s -> n; i++){
		
		m[i] = s -> bodies[i].mass;
		act[i] = s -> bodies[i].active;
		x[i] = s -> bodies[i].x;
		y[i] =  s -> bodies[i].y;
	}
	
	accelerations(s -> n, m, act, x, y, ax, ay);
	
	for( int i = 0; i < s -> n; i++){
		
		if(s -> bodies[i].active == 1){
			
			s -> bodies[i].vx = s -> bodies[i].vx + (h/2) * ax[i];
			s -> bodies[i].vy = s -> bodies[i].vy + (h/2) * ay[i];
			
		}
		
	}
	
	
}


//--------------------------------------------------------------
void stepRK4(simulation *s, float h){

float m[MAX_BODIES];
int act[MAX_BODIES]; 
float x0[MAX_BODIES], y0[MAX_BODIES], vx0[MAX_BODIES], vy0[MAX_BODIES]; 
float px[MAX_BODIES], py[MAX_BODIES]; 
float a1x[MAX_BODIES], a1y[MAX_BODIES], a2y[MAX_BODIES], a2x[MAX_BODIES], a3x[MAX_BODIES], a3y[MAX_BODIES], a4y[MAX_BODIES], a4x[MAX_BODIES]; 
float v2y[MAX_BODIES], v2x[MAX_BODIES], v3x[MAX_BODIES], v3y[MAX_BODIES], v4y[MAX_BODIES], v4x[MAX_BODIES]; 

	for( int i = 0; i < s -> n; i++){

		m[i] = s -> bodies[i].mass;
		act[i] = s -> bodies[i].active;
		x0[i] = s -> bodies[i].x;
		y0[i] =  s -> bodies[i].y;
		vx0[i] = s -> bodies[i].vx;
		vy0[i] =  s -> bodies[i].vy;

		
	}
	
	accelerations(s -> n, m, act, x0, y0, a1x, a1y);

	for( int i = 0; i < s -> n; i++){
		
		if(s -> bodies[i].active == 1){

		px[i] = x0[i] + (h/2) * vx0[i]; 
		py[i] = y0[i] + (h/2) * vy0[i]; 
		v2x[i] = vx0[i] + (h/2) * a1x[i]; 
		v2y[i] = vy0[i] + (h/2) * a1y[i]; 

		}
	}

	accelerations(s -> n, m, act, px, py, a2x, a2y);
	
	for( int i = 0; i < s -> n; i++){

		if(s -> bodies[i].active == 1){

		px[i] = x0[i] + (h/2) * v2x[i]; 
		py[i] = y0[i] + (h/2) * v2y[i]; 
		v3x[i] = vx0[i] + (h/2) * a2x[i]; 
		v3y[i] = vy0[i] + (h/2) * a2y[i]; 

		}
		
	}
	accelerations(s -> n, m, act, px, py, a3x, a3y);

	for( int i = 0; i < s -> n; i++){

		if(s -> bodies[i].active == 1){

		px[i] = x0[i] + (h) * v3x[i]; 
		py[i] = y0[i] + (h) * v3y[i]; 
		v4x[i] = vx0[i] + (h) * a3x[i]; 
		v4y[i] = vy0[i] + (h) * a3y[i];  

		}
		
	}
	accelerations(s -> n, m, act, px, py, a4x, a4y);

	for( int i = 0; i < s -> n; i++){

		if(s -> bodies[i].active == 1){

		s -> bodies[i].x = x0[i] + (h/6) * (vx0[i] + 2*v2x[i] + 2*v3x[i] + v4x[i]); 
		s -> bodies[i].y = y0[i] + (h/6) * (vy0[i] + 2*v2y[i] + 2*v3y[i] + v4y[i]); 
		s -> bodies[i].vx = vx0[i] + (h/6) * (a1x[i] + 2*a2x[i] + 2*a3x[i] + a4x[i]); 
		s -> bodies[i].vy = vy0[i] + (h/6) * (a1y[i] + 2*a2y[i] + 2*a3y[i] + a4y[i]); 

		}
		
	}

	
}



	


