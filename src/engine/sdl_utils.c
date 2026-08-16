#include "sdl_utils.h"
#include "SDL_audio.h"
#include "SDL_stdinc.h"
#include <SDL.h>
#include <SDL_image.h>
#include <assert.h>

int init() {
  if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    if(!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("IMG_Init Error: %s\n", IMG_GetError());
        return 1;
    }

    return 0;
}

SDL_Window* createWindow(const char* title, int x, int y, int w, int h, Uint32 flags) {
    SDL_Window* window = SDL_CreateWindow(title, x, y, w, h, flags);
    if(window == NULL) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        return NULL;
    }

    return window;
}

SDL_Renderer* createRenderer(SDL_Window* window) {
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(renderer == NULL) {
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        return NULL;
    }

    return renderer;
}

void openRecordingDevice(RecordingDeviceState* state, SDL_AudioCallback callback, void* userdata, int deviceIndex) {
  int numRecordingDevices = SDL_GetNumAudioDevices(SDL_TRUE);
  assert(numRecordingDevices > 0);

  SDL_AudioSpec expectedSpec;
  SDL_zero(expectedSpec);
  expectedSpec.freq = 44100;
  expectedSpec.format = AUDIO_S16;
  expectedSpec.channels = 1;
  expectedSpec.samples = 64;
  expectedSpec.callback = callback;
  expectedSpec.userdata = userdata;

  SDL_AudioSpec receivedSpec;
  SDL_zero(receivedSpec);
  state->openDeviceId = SDL_OpenAudioDevice(SDL_GetAudioDeviceName(deviceIndex, SDL_TRUE), SDL_TRUE, &expectedSpec, &receivedSpec, SDL_AUDIO_ALLOW_FORMAT_CHANGE);
  state->receivedDeviceAudioSpec = receivedSpec;

  SDL_PauseAudioDevice(state->openDeviceId, SDL_FALSE);
}

void closeRecordingDevice(int deviceId) {
  SDL_CloseAudioDevice(deviceId);
}

void initRecordingState(RecordingDeviceState *state) {
  SDL_AudioSpec dummy;
  SDL_zero(dummy);
  state->openDeviceId = -1;
  state->receivedDeviceAudioSpec = dummy;
}

SDL_Texture* createTexture(SDL_Renderer* renderer, const char* path) {
    SDL_Surface* surface = IMG_Load(path);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

void cleanup(SDL_Window* window, SDL_Renderer* renderer) {
    if(renderer) {
        SDL_DestroyRenderer(renderer);
    }
    if(window) {
        SDL_DestroyWindow(window);
    }

    SDL_Quit();
    IMG_Quit();
}

void destroyTexture(SDL_Texture* texture) {
    SDL_DestroyTexture(texture);
}
