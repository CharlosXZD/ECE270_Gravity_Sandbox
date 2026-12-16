//  simulation.h

#pragma once
#include <iostream>
#include <string>
#include <math.h>
#include <time.h>
#include <string>
#include <cstdio>
#include <cstdlib>

using namespace std;

#include "body.h"

#define MAX_BODIES 8

class simulation{
public:
	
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

};

	void stepEuler(simulation *s, float h);
	void stepVerlet(simulation *s, float h);
	void stepRK4(simulation *s, float h);
