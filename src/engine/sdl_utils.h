#ifndef SDL_UTILS_H
#define SDL_UTILS_H
#include <SDL.h>

typedef struct RecordingDeviceState {
  int openDeviceId;
  SDL_AudioSpec receivedDeviceAudioSpec;
} RecordingDeviceState;

int init();
SDL_Window* createWindow(const char*, int, int, int, int, Uint32);
SDL_Renderer* createRenderer(SDL_Window* window);
SDL_Texture* createTexture(SDL_Renderer* renderer, const char* path);
void openRecordingDevice(RecordingDeviceState* state, SDL_AudioCallback callback, void* userdata, int deviceIndex);
void closeRecordingDevice(int deviceId);
void initRecordingState(RecordingDeviceState *state);
void cleanup(SDL_Window* window, SDL_Renderer* renderer);
void destroyTexture(SDL_Texture* texture);

#endif
