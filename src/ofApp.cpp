#include "ofApp.h"

void ofApp::setup() {
    ofSetFrameRate(60);
    ofSetWindowTitle("Sound Bloom - sound-reactive visuals");
    ofBackground(10, 10, 20);
    ofEnableAlphaBlending();

    // Create particles at random positions
    for (int i = 0; i < 120; i++) {
        Particle p;
        p.pos = { ofRandomWidth(), ofRandomHeight() };
        p.vel = { ofRandom(-1, 1), ofRandom(-1, 1) };
        p.baseRadius = ofRandom(4, 14);
        p.hueOffset = ofRandom(-40, 40);
        particles.push_back(p);
    }

    // Open the default microphone: 1 input channel, 44.1 kHz
    ofSoundStreamSettings settings;
    settings.setInListener(this);
    settings.numInputChannels = 1;
    settings.numOutputChannels = 0;
    settings.sampleRate = 44100;
    settings.bufferSize = 512;
    soundStream.setup(settings);
}

// Runs on the audio thread: measure loudness (RMS) of each audio buffer
void ofApp::audioIn(ofSoundBuffer& buffer) {
    float rms = buffer.getRMSAmplitude();
    std::lock_guard<std::mutex> lock(volumeMutex);
    volume = rms;
}

void ofApp::update() {
    float v;
    {
        std::lock_guard<std::mutex> lock(volumeMutex);
        v = volume;
    }
    // Smooth the volume so the animation does not flicker
    smoothVolume = ofLerp(smoothVolume, v, 0.15f);
    float energy = ofClamp(smoothVolume * 25.0f, 0.0f, 3.0f);

    // Louder sound = faster particles
    for (auto& p : particles) {
        p.pos += p.vel * (1.0f + energy * 4.0f);
        if (p.pos.x < 0 || p.pos.x > ofGetWidth())  p.vel.x *= -1;
        if (p.pos.y < 0 || p.pos.y > ofGetHeight()) p.vel.y *= -1;
    }
}

void ofApp::draw() {
    float energy = ofClamp(smoothVolume * 25.0f, 0.0f, 3.0f);

    // Soft trail effect: draw a transparent rectangle instead of clearing the screen
    ofSetColor(10, 10, 20, 40);
    ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

    // Particles grow and glow with the sound
    for (auto& p : particles) {
        ofColor c = ofColor::fromHsb(fmod(baseHue + p.hueOffset + 255.0f, 255.0f), 200, 255, 180);
        ofSetColor(c);
        ofDrawCircle(p.pos, p.baseRadius * (1.0f + energy * 2.0f));
    }

    // A ring in the centre that pulses with the volume
    ofNoFill();
    ofSetLineWidth(3);
    ofSetColor(ofColor::fromHsb(fmod(baseHue + 128.0f, 255.0f), 160, 255, 220));
    ofDrawCircle(ofGetWidth() / 2, ofGetHeight() / 2, 60 + energy * 120);
    ofFill();

    ofSetColor(255);
    ofDrawBitmapString("Make some noise!  Move the mouse to change colours.  F = fullscreen", 20, 30);
}

void ofApp::mouseMoved(int x, int y) {
    baseHue = ofMap(x, 0, ofGetWidth(), 0, 255, true);
}

void ofApp::keyPressed(int key) {
    if (key == 'f' || key == 'F') ofToggleFullscreen();
}
