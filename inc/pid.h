/**
 * PID Controller for Temperature Control
 */

#ifndef PID_H
#define PID_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    /* Gains */
    float kp;           /* Proportional gain */
    float ki;           /* Integral gain */
    float kd;           /* Derivative gain */

    /* Setpoint */
    float setpoint;     /* Target value */

    /* State */
    float integral;     /* Accumulated error */
    float prev_error;   /* Previous error (for derivative) */

    /* Limits */
    float out_min;      /* Minimum output */
    float out_max;      /* Maximum output */
    float integral_max; /* Anti-windup limit */

    /* Timing */
    uint32_t last_time; /* Last update time (ms) */
    uint16_t sample_time_ms; /* Minimum time between updates */
} pid_controller_t;

/* Functions */
void pid_init(pid_controller_t *pid, float kp, float ki, float kd);
void pid_set_tunings(pid_controller_t *pid, float kp, float ki, float kd);
void pid_set_setpoint(pid_controller_t *pid, float setpoint);
void pid_set_limits(pid_controller_t *pid, float min, float max);
void pid_set_sample_time(pid_controller_t *pid, uint16_t ms);
float pid_compute(pid_controller_t *pid, float input, uint32_t now_ms);
void pid_reset(pid_controller_t *pid);

#endif /* PID_H */
