#include <cstdio>
#include <cmath>
#include "simulation.h"
#include "physics.h"

static void build(simulation *s, int withJupiter, const char *which){
	s->n = 0; s->time = 0;
	s->addBody("Sun", 1, 0, 0);
	if(which[0]=='E') s->addBody("Earth", 3.003e-6f, 1.0f, 0.4f+1.9f*2);
	if(which[0]=='M') s->addBody("Mars", 3.227e-7f, 1.524f, 0.4f+1.9f*3);
	if(which[0]=='J') s->addBody("Jupiter", 9.546e-4f, 5.203f, 0.4f+1.9f*4);
	if(withJupiter) s->addBody("Jupiter", 9.546e-4f, 5.203f, 0.4f+1.9f*4);
	s->centerOfMass();
}
int main(){
	const char *names[4]={"","Euler","Verlet","RK4"};
	printf("== TEST 1: Sun+Earth, h=0.01, 10000 steps (100 yr), baseline at t=0\n");
	for(int m=1;m<=3;m++){
		simulation s; build(&s,0,"E"); s.method=m;
		float E0=s.totalEnergy(), L0=s.angularMomentum();
		for(int k=0;k<10000;k++) s.step(0.01f);
		float d=distance(s.bodies[0].x,s.bodies[0].y,s.bodies[1].x,s.bodies[1].y);
		printf("%s  dist=%.6f  dE/E=%.3e  dL/L=%.3e\n",names[m],d,(s.totalEnergy()-E0)/fabs(E0),(s.angularMomentum()-L0)/fabs(L0));
	}
	printf("== TEST 2: Sun+Earth+Jupiter, h=0.01, 10000 steps\n");
	for(int m=1;m<=3;m++){
		simulation s; build(&s,1,"E"); s.method=m;
		float E0=s.totalEnergy(), L0=s.angularMomentum();
		for(int k=0;k<10000;k++) s.step(0.01f);
		float d=distance(s.bodies[0].x,s.bodies[0].y,s.bodies[1].x,s.bodies[1].y);
		printf("%s  Earth-Sun=%.4f  dE/E=%.3e  dL/L=%.3e\n",names[m],d,(s.totalEnergy()-E0)/fabs(E0),(s.angularMomentum()-L0)/fabs(L0));
	}
	printf("== TEST 3: Kepler periods, Sun+planet, RK4, h=0.002\n");
	const char *pl[3]={"E","M","J"}; float a[3]={1.0f,1.524f,5.203f};
	for(int p=0;p<3;p++){
		simulation s; build(&s,0,pl[p]); s.method=3;
		float h=0.002f;
		float ang0=atan2(s.bodies[1].y-s.bodies[0].y,s.bodies[1].x-s.bodies[0].x), prev=ang0, tot=0;
		double T=0; int k=0;
		while(k<10000000){
			s.step(h); k++;
			float an=atan2(s.bodies[1].y-s.bodies[0].y,s.bodies[1].x-s.bodies[0].x);
			float da=an-prev; if(da<-3.14159f) da+=6.2831853f; if(da>3.14159f) da-=6.2831853f;
			if(tot+da>=6.2831853f){ T=(k-1)*h + h*(6.2831853f-tot)/da; break;}
			tot+=da; prev=an;
		}
		printf("%s  a=%.3f  measured T=%.4f yr  predicted a^1.5=%.4f yr  diff=%.3f%%\n",pl[p],a[p],T,pow(a[p],1.5),100*(T-pow(a[p],1.5))/pow(a[p],1.5));
	}
	printf("== TEST 4: convergence, Sun+Earth, error of Earth position (relative to Sun) after 1 yr vs start\n");
	for(int m=1;m<=3;m++){
		printf("%s:",names[m]); float prevErr=0;
		for(int N=10,i=0;i<6;i++,N*=2){
			simulation s; build(&s,0,"E"); s.method=m;
			float rx0=s.bodies[1].x-s.bodies[0].x, ry0=s.bodies[1].y-s.bodies[0].y;
			float h=1.0f/N;
			for(int k=0;k<N;k++) s.step(h);
			float rx=s.bodies[1].x-s.bodies[0].x, ry=s.bodies[1].y-s.bodies[0].y;
			float err=sqrt((rx-rx0)*(rx-rx0)+(ry-ry0)*(ry-ry0));
			if(i>0) printf("  h=%.5f err=%.3e p=%.2f |",h,err,log(prevErr/err)/log(2.0)); else printf("  h=%.5f err=%.3e |",h,err);
			prevErr=err;
		}
		printf("\n");
	}
	return 0;
}
