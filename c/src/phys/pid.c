#include "pid.h"
#include <stdlib.h>


PidControl pid_init(double K_p, double K_i, double K_d,
        double min, double max,
        double* r, double* y, double *u)
{
    return (PidControl) {
        .K_p = K_p, .K_i = K_i, .K_d = K_d,
        .prev = 0, .acc = 0,
        .r  = r,
        .y  = y,
        .u  = u,
        .min = min,
        .max = max,
#if PID_METHOD == PID_RK4
        .half = 0,
#endif
    };
}

#if PID_METHOD == PID_RK4
static const double inv6 = 1.0/6;
#endif

void pid_compute(PidControl* pid, double dt)
{
    const double    r       = *pid->r,
                    y       = *pid->y,
                    min     = pid->min,
                    max     = pid->max,
#if PID_METHOD == PID_RK4
                    half    = pid->half,
#endif
                    prev    = pid->prev;

    // x_ref(t) - y(t)
    const double e = r - y;
    // Euler integration
    // y(n) = y(n-1) + dt * u(t)
#if PID_INTEGRATION_ANTI_WINDUP != 0
    // NOTE: might be able to optimize it
    // Save old value to restore in case of windup
    const double old_acc = pid->acc;
#endif

#if PID_METHOD == PID_EULER_F
    pid->acc += dt * e;
#elif PID_METHOD == PID_EULER_B
    pid->acc += dt * prev;
#elif PID_METHOD == PID_TRAP
    pid->acc += dt * (e + prev) * 0.5;
#elif PID_METHOD == PID_RK4
    pid->acc += dt * inv6 * (prev + e + 4 * half);
#else
    #error "Please, specify a valid PID_INTEGRATION_METHOD"
#endif

    // Compute PID components
    const double p = e,
                 i = pid->acc,
                 d = (e - prev) / dt;

    // Scale components
    const double u = pid->K_p * p + pid->K_i * i + pid->K_d * d;

    if (u < min) {
        *pid->u = min;
        #if PID_INTEGRATION_ANTI_WINDUP != 0
        pid->acc = old_acc;
        #endif
    } else if (u > max) {
        *pid->u = max;
        #if PID_INTEGRATION_ANTI_WINDUP != 0
        pid->acc = old_acc;
        #endif
    } else {
        *pid->u = u;
    }

    // Update values for next cycle
    pid->prev = e;
}

void pid_sample(PidControl* pid, double dt);
