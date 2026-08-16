#include <SDL.h>
#include "controls.h"
#include "game_state.h"
#include "game_actor.h"
#include "system.h"
#include "vector.h"
#include "game_systems.h"

void applyControls(GameState* state, GameActor* object) {
    if(object == NULL || (object->system & CONTROL) != CONTROL) {
        return;
    }

    Vector left =  (Vector){ .x = -0.5, .y = 0 };
    Vector right = (Vector){ .x =  0.5, .y = 0 };

    if(state->keyboardState[SDL_SCANCODE_A]) {
        addVector(&object->velocity, left);
    }
    if(state->keyboardState[SDL_SCANCODE_D]) {
        addVector(&object->velocity, right);
    }

    SDL_mutex* mutex = state->audioThreadMutex;
    SDL_LockMutex(mutex);
    if(state->lastSamplesAmplitude > 1 << 10) {
      if(object->velocity.y > -7.5) object->velocity.y = -0.5 * (state->lastSamplesAmplitude >> 10);
      state->lastSamplesAmplitude = 0;
    }
    SDL_UnlockMutex(mutex);
}

System controlsSystem = {
    CONTROL,
    &applyControls
};
