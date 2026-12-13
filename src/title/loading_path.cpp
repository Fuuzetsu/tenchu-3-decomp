#include "loading.h"

int advanceRoute(LoadingScreen *screen)
{
    int finished = 0;
    int result;
    switch (screen->routePhase) {
    case 0:
        for (;;) {
            result = readRouteCommand(screen);
            if (result)
                break;
        }
        if (result == -1)
            screen->routePhase = 10;
        else
            ++screen->routePhase;
        break;
    case 1:
        screen->position += screen->speed;
        if (screen->position > 1) {
            screen->position = 1;
            screen->routePhase = 0;
        }
        break;
    case 10:
        finished = 1;
        break;
    }
    return finished;
}

int readRouteCommand(LoadingScreen *screen)
{
    int result = 0;
    switch ((int)screen->command->op) {
    case RouteCommand::SetOrigin:
        screen->startX = screen->command->x;
        screen->startY = screen->command->y;
        screen->position = screen->command->duration;
        screen->fromStage = screen->command->stage;
        ++screen->command;
        screen->originX = screen->startX;
        screen->originY = screen->startY;
        break;
    case RouteCommand::Travel:
        screen->targetX = screen->command->x;
        screen->targetY = screen->command->y;
        // Fall through. A plain pan leaves the marker in place.
    case RouteCommand::Pan:
        screen->endX = screen->command->x;
        screen->endY = screen->command->y;
        screen->position = 0;
        screen->speed = 1.0f / screen->command->duration * .5f;
        ++screen->command;
        result = 1;
        break;
    case RouteCommand::End:
        result = -1;
        break;
    }
    return result;
}

// Adjacent quadratic B-spline spans share their endpoint.
void sampleLoadingTrail(Vec4 *out, const Vec4 *points, float t, int index)
{
    float u = 1 - t;
    float w0 = .5f * u * u;
    float b = u * t + .5f;
    float right = t * t * .5f;
    out->x = w0 * points[index].x + b * points[index + 1].x + right * points[index + 2].x;
    out->y = w0 * points[index].y + b * points[index + 1].y + right * points[index + 2].y;
}
