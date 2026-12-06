

https://github.com/user-attachments/assets/78a5c428-2d60-45fe-b6ee-07381f24741b











# Sound Bloom

A small sound-reactive visual made with **C++ and openFrameworks**.

Colourful particles move faster, grow and glow as the microphone gets louder, and a ring in the centre pulses with the volume. Moving the mouse changes the colour palette.

## How it works
- The app reads microphone input with `ofSoundStream`.
- For each audio buffer it measures loudness (RMS) on the audio thread, protected with a mutex.
- The volume is smoothed with linear interpolation to avoid flicker, then mapped to particle speed, size and the ring radius.
- A semi-transparent background creates soft motion trails.

## Controls
- Make noise / play music: visuals react
- Move the mouse: change colours
- `F`: toggle fullscreen

## Run it
1. Download openFrameworks (0.12.x) from https://openframeworks.cc/download/
2. Use the Project Generator to create a new project called `SoundBloom`.
3. Replace the files in its `src/` folder with the ones from this repository.
4. Build and run in Visual Studio (Windows) or Xcode (macOS).
