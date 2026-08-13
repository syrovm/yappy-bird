#include "game_actor.h"
#include <SDL.h>
#include "sdl_utils.h"

GameActor* createGameActor(CreateGameActorArgs args) {
    SDL_Texture* texture = createTexture(args.renderer, args.texturePath);
    GameActor* result = malloc(sizeof(GameActor));
    *result = (GameActor){
      .texture = texture,
      .system = 0,
      .textureWidth = args.textureWidth,
      .textureHeight = args.textureHeight,
      .spritesheetWidth = args.spritesheetWidth,
      .spritesheetHeight = args.spritesheetHeight,
      .position = args.position,
      .velocity = (Vector){ .x = 0, .y = 0 },
    };

    return result;
}
