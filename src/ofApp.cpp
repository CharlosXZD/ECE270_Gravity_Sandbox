#include "ofApp.h"
#include "physics.h"
#include "simulation.h"

//--------------------------------------------------------------

void ofApp::resetAll(){
	
	R = 12;
	W = ofGetWidth() - 300;
	H = ofGetHeight();
	
	h = 0.002;
	substeps = 8;
	
	E0 = 0;
	L0 = 0;
	
	simFinal.n = 0;
	simFinal.method = 2;
	simFinal.time = 0;
	
	selected = 0;
	paused = 0;
	
	camX = 0;
	camY = 0;
	
	
	simFinal.addBody("Sun", 1 , 0 , 0);
	simFinal.addBody("Mercury", 1.66e-7,   0.387, 0.4 + 1.9 * 0);
	simFinal.addBody("Venus",   2.447e-6,  0.723, 0.4 + 1.9 * 1);
	simFinal.addBody("Earth",   3.003e-6,  1.0,   0.4 + 1.9 * 2);
	simFinal.addBody("Mars",    3.227e-7,  1.524, 0.4 + 1.9 * 3);
	simFinal.addBody("Jupiter", 9.546e-4,  5.203, 0.4 + 1.9 * 4);
	simFinal.addBody("Saturn",  2.858e-4,  9.537, 0.4 + 1.9 * 5);
	
	bodyColor[0].set(255, 220, 0);
	radius[0] = 10;
	bodyColor[1].set(170, 170, 170);
	radius[1] = 3;
	bodyColor[2].set(230, 190, 120);
	radius[2] = 4;
	bodyColor[3].set(70, 130, 255);
	radius[3] = 4;
	bodyColor[4].set(220, 80, 50);
	radius[4] = 3;
	bodyColor[5].set(210, 150, 100);
	radius[5] = 8;
	bodyColor[6].set(235, 215, 150);
	radius[6] = 7;
	
	simFinal.centerOfMass();

	E0 = simFinal.totalEnergy();
	L0 = simFinal.angularMomentum();
	
	
}
//--------------------------------------------------------------

void ofApp::softReset(){
	
	W = ofGetWidth() - 300;
	H = ofGetHeight();
	
	h = 0.002;
	
	E0 = 0;
	L0 = 0;
	
	simFinal.n = 0;
	simFinal.method = 2;
	simFinal.time = 0;
	
	selected = 0;
	paused = 0;
	
	camX = 0;
	camY = 0;
	
	
	simFinal.addBody("Sun", 1 , 0 , 0);
	simFinal.addBody("Mercury", 1.66e-7,   0.387, 0.4 + 1.9 * 0);
	simFinal.addBody("Venus",   2.447e-6,  0.723, 0.4 + 1.9 * 1);
	simFinal.addBody("Earth",   3.003e-6,  1.0,   0.4 + 1.9 * 2);
	simFinal.addBody("Mars",    3.227e-7,  1.524, 0.4 + 1.9 * 3);
	simFinal.addBody("Jupiter", 9.546e-4,  5.203, 0.4 + 1.9 * 4);
	simFinal.addBody("Saturn",  2.858e-4,  9.537, 0.4 + 1.9 * 5);
	
	bodyColor[0].set(255, 220, 0);
	radius[0] = 10;
	bodyColor[1].set(170, 170, 170);
	radius[1] = 3;
	bodyColor[2].set(230, 190, 120);
	radius[2] = 4;
	bodyColor[3].set(70, 130, 255);
	radius[3] = 4;
	bodyColor[4].set(220, 80, 50);
	radius[4] = 3;
	bodyColor[5].set(210, 150, 100);
	radius[5] = 8;
	bodyColor[6].set(235, 215, 150);
	radius[6] = 7;
	
	simFinal.centerOfMass();

	E0 = simFinal.totalEnergy();
	L0 = simFinal.angularMomentum();
	
	
	
}


//--------------------------------------------------------------
void ofApp::setup(){

	resetAll();
	ofSetWindowTitle("Final Project");
	ofBackground(0, 0, 0);
	
}

//--------------------------------------------------------------
void ofApp::update(){
	
	W = ofGetWidth() - 300;
	H = ofGetHeight();
	

	if( paused == 0){
		
		for(int i = 0; i < substeps; i++){

			simFinal.step(h); 
			

			
		}
		
	

		for(int i = 0; i < simFinal.n; i++){
	
			if(simFinal.bodies[i].active == 1){
	
				simFinal.bodies[i].addTrailPoint(); 
	
				
			}
	
			
		}
	}

}

//--------------------------------------------------------------
void ofApp::draw(){

	drawBodies(); 
	drawReadout(); 
	drawPanel();
	
}

//--------------------------------------------------------------

void ofApp::drawPanel(){
	
	float dx  = simFinal.bodies[selected].x  - simFinal.bodies[0].x;
	float dy  = simFinal.bodies[selected].y  - simFinal.bodies[0].y;
	float dvx = simFinal.bodies[selected].vx - simFinal.bodies[0].vx;
	float dvy = simFinal.bodies[selected].vy - simFinal.bodies[0].vy;
	
	float dist  = distance(simFinal.bodies[selected].x, simFinal.bodies[selected].y, simFinal.bodies[0].x, simFinal.bodies[0].y);
	float speed = sqrt(dvx*dvx + dvy*dvy);
	
	float omega = 0;
		if (dist > 0) omega = (dx*dvy - dy*dvx) / (dist*dist);
	
	
	ofSetColor(245, 245, 245);
	ofDrawRectangle(W, 0, 300, H);
	
	ofSetColor(0, 0, 0);
	
	

	ofDrawBitmapString("Selected: " + simFinal.bodies[selected].name, W + 15, 20);
	ofDrawBitmapString("Mass: " + ofToString(simFinal.bodies[selected].mass, 9) + " solar masses" , W + 15, 38);
	ofDrawBitmapString("Controls", W + 15, 74);
	ofDrawBitmapString("Click    select a body", W + 15, 92);
	ofDrawBitmapString("+ / -    double / halve mass", W + 15, 110);
	ofDrawBitmapString("0 / u    remove / restore body", W + 15, 128);
	ofDrawBitmapString("1 2 3    Euler, Verlet, RK4", W + 15, 146);
	ofDrawBitmapString("Space    pause", W + 15, 164);
	ofDrawBitmapString("[ / ]    slower / faster", W + 15, 182);
	ofDrawBitmapString("z        inner / outer view", W + 15, 200);
	ofDrawBitmapString("s / d    zoom in / out", W + 15, 218);
	ofDrawBitmapString("arrows   move view", W + 15, 236);
	ofDrawBitmapString("c        center view", W + 15, 254);
	ofDrawBitmapString("t        Soft Reset", W + 15, 272);
	ofDrawBitmapString("r        reset all", W + 15, 290);
	
	ofDrawBitmapString("Info", W + 15, 320);
	ofDrawBitmapString("Radius:   " + ofToString(drawRadius[selected], 1) + " px", W + 15, 338);
	ofDrawBitmapString("Distance: " + ofToString(dist, 3)  + " AU (from Sun)", W + 15, 356);
	ofDrawBitmapString("Speed:    " + ofToString(speed, 3) + " AU/yr", W + 15, 374);
	ofDrawBitmapString("Ang. vel: " + ofToString(omega, 3) + " rad/yr", W + 15, 392);
	
	
	
}
//--------------------------------------------------------------

void ofApp::drawBodies(){
	
	float ratio;
	float r;
	

	for(int i = 0; i < simFinal.n; i++){
		
		if(simFinal.bodies[i].active == 1){
			
			px[i] = toPixelX(simFinal.bodies[i].x);
			py[i] = toPixelY(simFinal.bodies[i].y);
			
			ratio = simFinal.bodies[i].mass / simFinal.bodies[i].mass0;
			r = radius[i] * pow(ratio, 1.0/3.0);

			if (r > 40) r = 40;
			if (r < 2) r = 2;
			
			drawRadius[i] = r;
			

			ofSetColor(bodyColor[i]);
  			ofDrawCircle(px[i], py[i],r);

			if(i == selected){
				
				ofNoFill();  
				ofSetColor(255);  
				ofDrawCircle(px[i], py[i], r + 4);
				ofFill();
				
			}
			
		}

		

		for(int k = 1; k < simFinal.bodies[i].trailCount; k++){
			
			

			float alpha = mapRange(k, 0, simFinal.bodies[i].trailCount, 0, 200);      // old = faint, new = bright
			
			ofSetColor(bodyColor[i].r, bodyColor[i].g, bodyColor[i].b, alpha);
			
			ofDrawLine(toPixelX(simFinal.bodies[i].trailX[k-1]), toPixelY(simFinal.bodies[i].trailY[k-1]) , toPixelX(simFinal.bodies[i].trailX[k]), toPixelY(simFinal.bodies[i].trailY[k]));
		}
		
	}
	
	
}

//--------------------------------------------------------------
void ofApp::drawReadout(){
	
	string name;

	if(simFinal.method == 1){

		name = "Euler"; 
		
	}

	if(simFinal.method == 2){

		name = "Verlet"; 
		
	}
	
	if(simFinal.method == 3){

		name = "RK4"; 
		
	}

	float E = simFinal.totalEnergy(); 
	float L = simFinal.angularMomentum(); 
	float dE = ( E - E0) / fabs(E0);
  	float dL = ( L - L0) / fabs(L0);
	float yearsPerFrame  = substeps * h;
	float yearsPerSecond = yearsPerFrame * ofGetFrameRate();
	
	if(paused == 1) yearsPerSecond = 0;

	string line_0 = "t = " + ofToString(simFinal.time, 2) + " yr   " + name + "   h = " + ofToString(h, 3);
	string line_1 = "dE/E = " + ofToString(dE, 7) + "   dL/L = " + ofToString(dL, 7);
	ofSetColor(255);
	
	ofDrawBitmapString(line_0, 10, 20);
	ofDrawBitmapString(line_1, 10, 38);
	ofDrawBitmapString("Sim speed: " + ofToString(yearsPerSecond, 2) + " yr/s", 10, 56);
	ofDrawBitmapString("Substeps:  " + ofToString(substeps) + "  (" + ofToString(yearsPerFrame, 3) + " yr/frame)", 10, 74);
	
	string list = ""; 
	
	for(int i = 0; i < simFinal.n; i++){
		
		if(simFinal.bodies[i].active == 0){

			if(list != ""){

				list = list + ", "; 
				
			}
			
			list = list + simFinal.bodies[i].name;
			
		}
		
	}

	if(list != ""){
		
		ofSetColor(255, 165, 0);
		ofDrawBitmapString("removed or ejected: " + list, 10, H - 20);
	}
	
	

	
	
	
	
	ofSetColor(255);
}


//--------------------------------------------------------------

float ofApp::toPixelX(float x){

	float retX = 0;

	retX = mapRange(x, camX - R * W / H, camX + R * W / H, 0, W);

	return(retX);

}

//--------------------------------------------------------------

float ofApp::toPixelY(float y){

	float retY = 0; 

	retY = mapRange(y, camY - R, camY + R, H, 0);
	
	return(retY);
	
}


//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	

	// add mass
	if (key == '+' || key == '=' ){
		
		simFinal.setMass(selected, simFinal.bodies[selected].mass * 2);
		E0 = simFinal.totalEnergy();
		L0 = simFinal.angularMomentum();
		
	}

	// substract mass 
	if(key == '-'){
		
		simFinal.setMass(selected, simFinal.bodies[selected].mass / 2);
		E0 = simFinal.totalEnergy();
		L0 = simFinal.angularMomentum();
		
	}

	//remove body
	if(key == '0'){
		
		simFinal.removeBody(selected);
		E0 = simFinal.totalEnergy();
		L0 = simFinal.angularMomentum();
		
	}

	//restore 
	if(key == 'u'){
		
		simFinal.restoreBody(selected);
		E0 = simFinal.totalEnergy();
		L0 = simFinal.angularMomentum();
		
	}
	
	if(key == '1'){
		
		simFinal.method = 1;
		
	}
	
	if(key == '2'){
		
		simFinal.method = 2;
		
	}
	
	if(key == '3'){
		
		simFinal.method = 3;
		
	}
	
	if(key == ' '){
		
		if(paused == 0) paused = 1;
		else paused = 0 ;
		
	}
	
	if(key == '['){
		
		if (substeps > 1)  substeps = substeps - 1;
		
	}
	
	if(key == ']'){
		
		if (substeps < 40)  substeps = substeps + 1;
		
	}
	
	if(key == 'z'){
		
		if (R < 5)  R = 10.8;
		else R = 1.8;
		
	}
	
	if(key == 's'){
		
		if (R > 1)  R = R - 1;
		else R = R - 0.5;
		
		
	}
	
	if(key == 'd'){
		
		if (R < 50)  R = R + 1;
		
		
	}
	
	if(key == OF_KEY_RIGHT){
		
		camX = camX +  0.1 * R;
		
		
	}
	
	if(key == OF_KEY_LEFT){
		
		
		camX = camX - 0.1 * R;
		
	}
	
	if(key == OF_KEY_UP){
		
		camY = camY + 0.1 * R;
		
		
	}
	
	if(key == OF_KEY_DOWN){
		
		
		camY = camY - 0.1 * R;
		
	}
	
	if(key == 'c'){
		
		camX = 0;
		camY = 0;
		
		
	}
	
	
	if(key == 'r'){
		
		resetAll();
		
		
	}
	
	if(key == 't'){
		
		softReset();
		
		
	}

}
//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
	
	float best = 18;
	int found = -1;
	
	for(int i = 0; i < simFinal.n; i++){
		
		if(simFinal.bodies[i].active == 1){
			
			float d = distance(x, y, px[i], py[i]);
			
			if (d < best){
				
				best = d;
				found = i;
			}
		}
		
	}
	
	if (found != -1){
		
		selected = found;
	}
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
