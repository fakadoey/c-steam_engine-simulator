#include "stdio.h"

typedef struct SteamEngine
{
    double boiler_pressure; /* bar */
    double flywheel_angle;  /* radians */
    double omega;           /* rad/s */
    double inertia;         /* kg*m^2 */
    double throttle;        /* 0.0 to 1.0 */
};

int main(){
    printf("Hello World!");

    return 0;
}