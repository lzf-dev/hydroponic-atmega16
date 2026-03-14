/**
 * PID Controller Implementation
 */

#include "config.h"
#include "pid.h"

void pid_init(pid_controller_t *pid, float kp, float ki, float kd) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;

    pid->setpoint = 22.0f;  /* Default target temp */
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;

    pid->out_min = 0.0f;
    pid->out_max = 100.0f;
    pid->integral_max = 50.0f;

    pid->last_time = 0;
    pid->sample_time_ms = 1000;  /* 1 second default */
}

void pid_set_tunings(pid_controller_t *pid, float kp, float ki, float kd) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
}

void pid_set_setpoint(pid_controller_t *pid, float setpoint) {
    pid->setpoint = setpoint;
}

void pid_set_limits(pid_controller_t *pid, float min, float max) {
    pid->out_min = min;
    pid->out_max = max;
}

void pid_set_sample_time(pid_controller_t *pid, uint16_t ms) {
    pid->sample_time_ms = ms;
}

float pid_compute(pid_controller_t *pid, float input, uint32_t now_ms) {
    /* Check if enough time has passed */
    uint32_t dt_ms = now_ms - pid->last_time;
    if (dt_ms < pid->sample_time_ms) {
        /* Return last output (maintain state) */
        return pid->out_min;  /* Or could store last output */
    }

    float dt = dt_ms / 1000.0f;  /* Convert to seconds */

    /* Calculate error */
    float error = pid->setpoint - input;

    /* Proportional term */
    float p_term = pid->kp * error;

    /* Integral term (with anti-windup) */
    pid->integral += error * dt;
    if (pid->integral > pid->integral_max) {
        pid->integral = pid->integral_max;
    } else if (pid->integral < -pid->integral_max) {
        pid->integral = -pid->integral_max;
    }
    float i_term = pid->ki * pid->integral;

    /* Derivative term (on measurement to avoid derivative kick) */
    float derivative = (error - pid->prev_error) / dt;
    float d_term = pid->kd * derivative;

    /* Calculate output */
    float output = p_term + i_term + d_term;

    /* Clamp output */
    if (output > pid->out_max) {
        output = pid->out_max;
    } else if (output < pid->out_min) {
        output = pid->out_min;
    }

    /* Save state */
    pid->prev_error = error;
    pid->last_time = now_ms;

    return output;
}

void pid_reset(pid_controller_t *pid) {
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
    pid->last_time = 0;
}


