#pragma once

// If not specified, do not enable anti-windup
#ifndef PID_ANTI_WINDUP
#define PID_ANTI_WINDUP 0
#endif

#define PID_EULER_F 1
#define PID_EULER_B 2
#define PID_TRAP 3
#define PID_RK4 4

// If not specified, use forward euler
#ifndef PID_METHOD
#define PID_METHOD PID_EULER_F
#endif

typedef struct {
    const double K_p, K_i, K_d;
    const double *const r, *const y;
    double *const u;
    double prev, acc;
    const double min, max;
#if PID_METHOD == PID_RK4
    double half;
#endif
} PidControl;

/**
 * @brief Create and initialize PID
 *
 * @param K_p Proportional constant
 * @param K_i Integral constant
 * @param K_d Derivative constant
 * @param min Minimum possible value of u
 * @param max Maximum possible value of u
 * @param r Reference value
 * @param y Measured value
 * @param u Input value (PID output)
 * @return PidControl structure
 */
PidControl pid_init(double K_p, double K_i, double K_d,
        double min, double max,
        double* r, double* y, double *u);

/**
 * @brief Compute PID process
 *
 * @param pid PidControl structure
 * @param dt Time interval
 */
void pid_compute(PidControl *pid, double dt);

#if PID_METHOD == PID_RK4
/**
 * @brief Sample half step (available only if PID_METHOD is PID_RK4
 *
 * @param pid PidControl structure
 * @param dt Time interval
 */
inline void pid_half(PidControl *pid)
{
    pid->half = *pid->r - *pid->y;
}
#endif
