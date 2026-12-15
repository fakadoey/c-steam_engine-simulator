#include "stdio.h"
#include <math.h>

#ifndef PI
#define PI 3.14159265358979323846
#endif


typedef struct
{
    double boiler_pressure; /* bar */
    double flywheel_angle;  /* radians */
    double omega;           /* rad/s */
    double inertia;         /* kg*m^2 */
    double throttle;        /* 0.0 to 1.0 */
} SteamEngine;

static void tick_pressure(SteamEngine *engine, double dt);
static double wrap_two_pi(double angle); // To make sure the flywheel angle is is within the 0 to 2pi radians (a full circle)
static void step_rotation(SteamEngine *e, double dt); // advances the flywheel's spin speed (omega) and angle (flywheel_angle) by dt

int main(){

    SteamEngine engine = {
        .boiler_pressure = 8.0,
        .flywheel_angle = 0.3,
        .omega = 0.0,
        .inertia = 1.5,
        .throttle = 0.8
    };

    printf("Before: P = %.2f bar\n", engine.boiler_pressure);
    tick_pressure(&engine, 0.1);

    printf("After:  P = %.2f bar\n", engine.boiler_pressure);

    double dt = 0.05;

    for (int i = 0; i < 10; i++)
    {
        step_rotation(&engine, dt);
        double rpm = (engine.omega * 60.0) / (2.0 * PI);
        printf("step %2d | angle = %.2f rad | omega = %.2f rad/s | RPM = %.1f\n",
               i + 1, engine.flywheel_angle, engine.omega, rpm);
    }

    return 0;
}

static void tick_pressure(SteamEngine *engine, double dt){
    double target_pressure = 2.0 + 10.0 * engine->throttle;
    engine->boiler_pressure += (target_pressure - engine->boiler_pressure) * 0.7 * dt;
}

static double wrap_two_pi(double angle) {
    double two_pi = 2.0 * PI;
    while(angle >= two_pi) angle -= two_pi;
    while(angle <=two_pi) angle += two_pi;
    return angle;
}

static void step_rotation(SteamEngine *e, double dt) {
    double sin_t = sin(e->flywheel_angle);
    double drive_torque = (sin_t > 0.0) ? (e->boiler_pressure * e->throttle * sin_t * 3.0) : 0.0;

    double drag_torque = 0.4 * e->omega;

    double net_torque = drive_torque - drag_torque;
    double alpha = net_torque / e->inertia;

    e->omega += alpha * dt;
    if (e->omega < 0.0)
    {
        e->omega = 0.0;
    }

    e->flywheel_angle = wrap_two_pi(e->flywheel_angle + e->omega * dt);
}