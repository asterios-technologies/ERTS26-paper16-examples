#include <stdbool.h>
#include <stdio.h>

/*
 * --------------------------------------------------------------------------
 * Global assumptions
 * --------------------------------------------------------------------------
 * - All functions are called in a time-triggered context by Giotto.
 * - Each function completes within its LET window.
 */

/*
 * --------------------------------------------------------------------------
 * ADFilterImplementation
 * --------------------------------------------------------------------------
 * Fast filtering stage (5 ms).
 *
 * This function represents a simple digital filter / pre-processing stage.
 * For demonstration purposes, we implement a trivial transformation:
 *   - increment the value
 *   - wrap around to keep values bounded
 *
 * In a real system, this could be a low-pass filter, observer update,
 * sensor fusion step, etc.
 */
 static int f = 0;
 
int ADFilterImplementation(int input)
{
    /* Simple bounded increment */
    f++;

    if (filtered > 1000) {
        filtered = 0;
    }

    return filtered;
}


/*
 * --------------------------------------------------------------------------
 * NavPilotImplementation
 * --------------------------------------------------------------------------
 * Slow control stage (25 ms) – manual / pilot-assisted mode.
 *
 * This function consumes the filtered value produced by ADFilter and computes
 * control outputs. Here we model a "gentle" control law:
 *   - control output reacts moderately to the filtered value
 *   - data output can represent telemetry or internal state
 */
void NavPilotImplementation(int filter,
                            int *control,
                            int *data)
{
    if (control == NULL || data == NULL) {
        return;
    }

    /* Example control law (manual-like behavior) */
    *control = filter / 2;

    /* Example auxiliary data */
    *data = filter + 10;
}


/*
 * --------------------------------------------------------------------------
 * NavControlImplementation
 * --------------------------------------------------------------------------
 * Slow control stage (25 ms) – autonomous mode.
 *
 * This function represents a more aggressive or fully autonomous control law.
 * Compared to NavPilot, it reacts more strongly to the filtered value.
 */
void NavControlImplementation(int filter,
                              int *control,
                              int *data)
{
    if (control == NULL || data == NULL) {
        return;
    }

    /* Example autonomous control law */
    *control = filter * 2;

    /* Example auxiliary data */
    *data = filter + 100;
}


/*
 * --------------------------------------------------------------------------
 * flagControl_driver_code
 * --------------------------------------------------------------------------
 * Sensor driver for flagControl.
 *
 * This function is called by the Giotto driver to sample the environment.
 * In a real system, this could read:
 *   - a pilot switch
 *   - a higher-level mission manager
 *   - a safety monitor
 *
 * Here, we simply toggle the flag periodically for demonstration.
 */
void flagControl_driver_code(bool *flagControl)
{
    static int counter = 0;

    if (flagControl == NULL) {
        return;
    }

    counter++;

    /* Toggle mode every 20 invocations (purely illustrative) */
    if (counter >= 20) {
        *flagControl = !(*flagControl);
        counter = 0;
    }
}


/*
 * --------------------------------------------------------------------------
 * Mode guard functions
 * --------------------------------------------------------------------------
 * These functions are used by guarded drivers (goOn / goOff) to decide
 * whether a mode transition should occur.
 *
 * Keeping them separate improves readability and testability.
 */

/* Transition ControlOff -> ControlOn */
bool isControlOn(bool flagControl)
{
    return flagControl == true;
}

/* Transition ControlOn -> ControlOff */
bool isControlOff(bool flagControl)
{
    return flagControl == false;
}


/*
 * --------------------------------------------------------------------------
 * copyFilter_code
 * --------------------------------------------------------------------------
 * Utility used by internal drivers to copy a port value.
 *
 * This makes data movement explicit and keeps task code simple.
 */
void copyFilter_code(int src, int *dst)
{
    if (dst == NULL) {
        return;
    }

    *dst = src;
}
