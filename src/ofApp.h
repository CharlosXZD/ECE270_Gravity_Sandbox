#pragma once

#include "ofMain.h"
#include "simulation.h"


class ofApp : public ofBaseApp{
	public:
	 
			simulation test;
			simulation simFinal;
	
			
			float W; 
			float H; 
			float h;
	
			int selected;
			int substeps;
			int paused;
	
			float E0;
			float L0;
	
		
			float px[MAX_BODIES];
			float py[MAX_BODIES];
	
			ofColor bodyColor[MAX_BODIES];
			float radius[MAX_BODIES];
			float drawRadius[MAX_BODIES];
	
			float camX, camY;
			float R; 
	
	
			void setup();
			void update();
			
			void draw();
			void drawPanel();
			void drawBodies(); 
			void drawReadout();
			
			
			float toPixelX(float x); 
			float toPixelY(float y);
	
			void resetAll();
			void softReset();
			
			void keyPressed(int key);
			void keyReleased(int key);
			void mouseMoved(int x, int y);
			void mouseDragged(int x, int y, int button);
			void mousePressed(int x, int y, int button);
			void mouseReleased(int x, int y, int button);
			void mouseEntered(int x, int y);
			void mouseExited(int x, int y);
			void windowResized(int w, int h);
			void dragEvent(ofDragInfo dragInfo);
			void gotMessage(ofMessage msg);
			
};
