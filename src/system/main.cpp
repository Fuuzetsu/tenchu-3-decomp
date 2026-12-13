#include "application.h"

#ifdef __GNUC__
#define main gameEntry
#endif

void main()
{
    GameApplication game;
    if (game.create() < 0)
        return;
    game.run();
}
