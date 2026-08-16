#ifndef GAME_STATE_H
#define GAME_STATE_H
#include <SDL.h>
#include "game_actor.h"
#include "sdl_utils.h"

struct GameActor;
typedef struct GameState {
    struct GameActor** objects;
    const Uint8* keyboardState;
    RecordingDeviceState recordingDeviceState;
    SDL_mutex* audioThreadMutex;
    int lastSamplesAmplitude;
    size_t object_length;
    SDL_Renderer *renderer;
    Uint64 frameCount;
} GameState;

void initState(GameState* state, SDL_Renderer*);
void renderFrame(GameState* state);
void addObject(GameState* state, struct GameActor* object);
void addRecordingDevice(GameState* state, SDL_AudioCallback callback, int deviceId);
void removeRecordingDevice(GameState *state);
void removeObject(GameState* state, struct GameActor* object);
void deallocState(GameState* state);

#endif
