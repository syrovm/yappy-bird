#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H
#include <SDL.h>
#include "vector.h"

typedef struct GameActor {
    SDL_Texture* texture;
    int system;
    int textureWidth;
    int textureHeight;
    int spritesheetWidth;
    int spritesheetHeight;
    Vector position;
    Vector velocity;
} GameActor;

typedef struct CreateGameActorArgs {
  SDL_Renderer *renderer;
  const char *texturePath;
  Vector position;
  int textureWidth;
  int textureHeight;
  int spritesheetWidth;
  int spritesheetHeight;
} CreateGameActorArgs;

GameActor* createGameActor(CreateGameActorArgs);

#endif
