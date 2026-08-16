#include "game_state.h"
#include "sdl_utils.h"
#include <SDL.h>

void initState(GameState* state, SDL_Renderer* renderer) {
    RecordingDeviceState initRecordingDeviceState;
    initRecordingState(&initRecordingDeviceState);
    state->objects = NULL;
    state->keyboardState = SDL_GetKeyboardState(NULL);
    state->recordingDeviceState = initRecordingDeviceState;
    state->audioThreadMutex = SDL_CreateMutex();
    state->lastSamplesAmplitude = 0;
    state->object_length = 0;
    state->renderer = renderer;
    state->frameCount = 0;
    SDL_PumpEvents();
}

void renderFrame(GameState* state) {
    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255);
    SDL_RenderClear(state->renderer);
    if(!state->objects)
        return;
    for(int i = 0; i < state->object_length; i++) {
        GameActor* object = state->objects[i];
        SDL_Rect destRect = (SDL_Rect){
            .x = object->position.x,
            .y = object->position.y,
            .w = object->textureWidth,
            .h = object->textureHeight
        };
        if(object != NULL) {
            SDL_RenderCopy(state->renderer, object->texture, NULL, &destRect);
        }
    }
    SDL_RenderPresent(state->renderer);
    state->frameCount++;
}

void addObject(GameState* state, GameActor* object) {
    if(state->objects == NULL) {
        state->object_length = 1;
        state->objects = malloc(sizeof(GameActor*));
    }
    else
        state->objects = realloc(state->objects, sizeof(GameActor*) * (++state->object_length));
    state->objects[state->object_length - 1] = object;
}

void addRecordingDevice(GameState* state, SDL_AudioCallback callback, int deviceId) {
  RecordingDeviceState recordingDeviceState;
  openRecordingDevice(&recordingDeviceState, callback, state, deviceId);
  state->recordingDeviceState = recordingDeviceState;
  state->lastSamplesAmplitude = 0;
}

void removeRecordingDevice(GameState* state) {
  if(state->recordingDeviceState.openDeviceId == -1) return;
  closeRecordingDevice(state->recordingDeviceState.openDeviceId);
  RecordingDeviceState initRecordingDeviceState;
  initRecordingState(&initRecordingDeviceState);
  state->recordingDeviceState = initRecordingDeviceState;
}

void destroyGameActor(GameActor* object) {
    if(object != NULL) {
        SDL_DestroyTexture(object->texture);
    }
    free(object);
}

void removeObject(GameState* state, GameActor* object) {
    int indexToRemove = -1;
    for(int i = 0; i < state->object_length; i++) {
        if(state->objects[i] == object) {
            indexToRemove = i;
            break;
        }
    }

    if(indexToRemove != -1) {
        destroyGameActor(state->objects[indexToRemove]); 
        for(int i = indexToRemove; i < state->object_length - 1; i++) {
            state->objects[i] = state->objects[i + 1];
        }

        state->object_length -= 1;
        if(state->object_length > 0)
            state->objects = realloc(state->objects, sizeof(GameActor*) * (state->object_length));
        else
            free(state->objects);
    }
}

void deallocState(GameState* state) {
    for(int i = 0; i < state->object_length; i++) {
        removeObject(state, state->objects[i]);
    }
    SDL_DestroyRenderer(state->renderer);
}

