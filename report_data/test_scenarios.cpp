#include <cstdio>
#include <cmath>
#include "simulation.h"
#include "physics.h"
static void setup(simulation *s){
	s->addBody("Sun",1,0,0); s->addBody("Mercury",1.66e-7f,0.387f,0.4f+1.9f*0); s->addBody("Venus",2.447e-6f,0.723f,0.4f+1.9f*1);
	s->addBody("Earth",3.003e-6f,1.0f,0.4f+1.9f*2); s->addBody("Mars",3.227e-7f,1.524f,0.4f+1.9f*3);
	s->addBody("Jupiter",9.546e-4f,5.203f,0.4f+1.9f*4); s->addBody("Saturn",2.858e-4f,9.537f,0.4f+1.9f*5); s->centerOfMass();
}
static void run(const char *label, int mode, int method){
	simulation s; setup(&s); s.method=method;
	if(mode==1) s.setMass(5, s.bodies[5].mass*1000);
	if(mode==2) s.removeBody(5);
	float E0=s.totalEnergy(), L0=s.angularMomentum();
	float maxr[8]={0}; float minEarth=9;
	for(int k=0;k<50000;k++){ s.step(0.002f);
		for(int i=0;i<s.n;i++) if(s.bodies[i].active){ float r=sqrt(s.bodies[i].x*s.bodies[i].x+s.bodies[i].y*s.bodies[i].y); if(r>maxr[i]) maxr[i]=r; } }
	printf("%s method=%d t=%.0f yr: dE/E=%.2e dL/L=%.2e  max r from origin:",label,method,s.time,(s.totalEnergy()-E0)/fabs(E0),(s.angularMomentum()-L0)/fabs(L0));
	for(int i=0;i<s.n;i++) if(s.bodies[i].active) printf(" %s=%.2f",s.bodies[i].name.c_str(),maxr[i]); printf("\n");
}
int main(){
	run("normal",0,2); run("normal",0,3);
	run("Jupiter x1000",1,2); run("Jupiter x1000",1,3);
	run("Jupiter removed",2,2); run("Jupiter removed",2,3);
	// unchanged Euler for contrast
	run("normal",0,1);
}
