#include <cstdio>
#include <cmath>
#include "simulation.h"
#include "physics.h"
int main(){
	FILE *f=fopen("drift.csv","w"); fprintf(f,"t,euler,verlet,rk4\n");
	simulation s[3];
	float E0[3];
	for(int m=0;m<3;m++){ s[m].addBody("Sun",1,0,0); s[m].addBody("Earth",3.003e-6f,1.0f,0.4f+1.9f*2); s[m].addBody("Jupiter",9.546e-4f,5.203f,0.4f+1.9f*4); s[m].centerOfMass(); s[m].method=m+1; E0[m]=s[m].totalEnergy(); }
	for(int k=0;k<=10000;k++){
		if(k%100==0){ fprintf(f,"%g",k*0.01); for(int m=0;m<3;m++) fprintf(f,",%g",fabs((s[m].totalEnergy()-E0[m])/E0[m])); fprintf(f,"\n"); }
		for(int m=0;m<3;m++) s[m].step(0.01f);
	}
	fclose(f);
	FILE *g=fopen("conv.csv","w"); fprintf(g,"h,euler,verlet,rk4\n");
	for(int N=10,i=0;i<7;i++,N*=2){ float h=1.0f/N; fprintf(g,"%g",h);
		for(int m=1;m<=3;m++){ simulation q; q.addBody("Sun",1,0,0); q.addBody("Earth",3.003e-6f,1.0f,0.4f+1.9f*2); q.centerOfMass(); q.method=m;
			float rx0=q.bodies[1].x-q.bodies[0].x, ry0=q.bodies[1].y-q.bodies[0].y;
			for(int k=0;k<N;k++) q.step(h);
			float rx=q.bodies[1].x-q.bodies[0].x, ry=q.bodies[1].y-q.bodies[0].y;
			fprintf(g,",%g",sqrt((rx-rx0)*(rx-rx0)+(ry-ry0)*(ry-ry0))); }
		fprintf(g,"\n"); }
	fclose(g);
}
