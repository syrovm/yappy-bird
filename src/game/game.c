#include <SDL.h>
#include <assert.h>
#include "game_state.h"
#include "game_actor.h"
#include "system.h"
#include "game_systems.h"
#include "vector.h"

int max(int a, int b) {
  if(a > b)
    return a;
  else
    return b;
}

void callback(void* userdata, Uint8* stream, int len) {
  GameState* state = (GameState*)userdata;
  SDL_mutex* mutex = state->audioThreadMutex;
  Sint16* samples = (Sint16*)stream;
  int numSamples = len / sizeof(Sint16);
  SDL_LockMutex(mutex);
  for(int n = 0; n < numSamples; n++) {
    state->lastSamplesAmplitude = max(state->lastSamplesAmplitude, samples[n]);
  }
  SDL_UnlockMutex(mutex);
}

void initGame(GameState* state) {
  int numMics = SDL_GetNumAudioDevices(SDL_TRUE);
  assert(numMics > 0);
  
  GameActor *smile = createGameActor((CreateGameActorArgs){
      .renderer = state->renderer,
      .texturePath = "assets/smile.jpg",
      .position = (Vector){.x = 250, .y = 0},
      .textureWidth = 50,
      .textureHeight = 50,
      .spritesheetWidth = 50,
      .spritesheetHeight = 50
    });
  applySystem(smile, MOVEMENT|CONTROL|GRAVITY);
  addObject(state, smile);
  addRecordingDevice(state, callback, 1);
  SDL_Delay(2000);
}

void loop(GameState* state) {
    System* systems = getGameSystems();
    for(int i = 0; i < state->object_length; i++) {
        for(int j = 0; j < GAME_SYSTEMS_LENGTH; j++) {
            System system = systems[j];
            system.applySystem(state, state->objects[i]);
        }
    }
    renderFrame(state);
    free(systems);

    //TODO framerate
    SDL_Delay(1000/60);
}
