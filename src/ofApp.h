#pragma once
#include "ofMain.h"

// A small sound-reactive visual: circles pulse and change colour with the microphone volume.
struct Particle {
    glm::vec2 pos;
    glm::vec2 vel;
    float baseRadius;
    float hueOffset;
};

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void update() override;
    void draw() override;
    void keyPressed(int key) override;
    void mouseMoved(int x, int y) override;
    void audioIn(ofSoundBuffer& buffer) override;

private:
    ofSoundStream soundStream;
    std::vector<Particle> particles;

    float volume = 0.0f;         // raw volume from the microphone (updated on audio thread)
    float smoothVolume = 0.0f;   // smoothed volume used for drawing
    float baseHue = 150.0f;      // colour base, changed with the mouse
    std::mutex volumeMutex;
};
