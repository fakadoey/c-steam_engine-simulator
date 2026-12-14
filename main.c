#include "stdio.h"

typedef struct
{
    double boiler_pressure; /* bar */
    double flywheel_angle;  /* radians */
    double omega;           /* rad/s */
    double inertia;         /* kg*m^2 */
    double throttle;        /* 0.0 to 1.0 */
} SteamEngine;

static void tick_pressure(SteamEngine *engine, double dt);

int main(){

    SteamEngine engine = {
        .boiler_pressure = 5.0,
        .flywheel_angle = 0.0,
        .omega = 0.0,
        .throttle = 0.8
    };

    printf("Before: P = %.2f bar\n", engine.boiler_pressure);
    tick_pressure(&engine, 0.1);

    printf("After:  P = %.2f bar\n", engine.boiler_pressure);

    return 0;
}

static void tick_pressure(SteamEngine *engine, double dt){
    double target_pressure = 2.0 + 10.0 * engine->throttle;
    engine->boiler_pressure += (target_pressure - engine->boiler_pressure) * 0.7 * dt;
}