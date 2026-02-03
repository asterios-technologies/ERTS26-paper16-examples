#include <stdbool.h>
#include <time.h>
#include <stdint.h>

/* ============================================================
 *  Execution counters (proof)
 * ============================================================ */
static unsigned long c_adfilter   = 0;
static unsigned long c_navpilot   = 0;
static unsigned long c_navcontrol = 0;

/* ============================================================
 *  Init functions
 * ============================================================ */
int InitFilter(void)  { return 0; }
int InitControl(void) { return 0; }
int InitData(void)    { return 0; }
bool InitFlag(void)   { return false; }

/* ============================================================
 *  Sleep helper (nanoseconds)
 * ============================================================ */
static inline void sleep_ns(uint64_t ns)
{
    struct timespec req;
    req.tv_sec  = ns / 1000000000ull;
    req.tv_nsec = ns % 1000000000ull;
    nanosleep(&req, NULL);
}

/* ============================================================
 *  FAST task (5 ms period)
 *  -> make it ~0.8 ms visible in the trace
 * ============================================================ */
int ADFilterImplementation()
{
    c_adfilter++;

    /* Artificial execution time for tracing visibility */
    sleep_ns(1000000);   // 1 ms

    return c_adfilter % 1000;
}

/* ============================================================
 *  SLOW tasks (25 ms period)
 *  -> make them ~3 ms visible in the trace
 * ============================================================ */
void NavPilotImplementation(int filter, int *control, int *data)
{
    (void)filter;
    (void)control;
    (void)data;
    c_navpilot++;

    /* Artificial execution time */
    sleep_ns(5000000);  // 5 ms
}

void NavControlImplementation(int filter, int *control, int *data)
{
    (void)filter;
    (void)control;
    (void)data;
    c_navcontrol++;

    /* Artificial execution time */
    sleep_ns(8000000);  // 8 ms
}

/* ============================================================
 *  Mode guards
 * ============================================================ */
bool isControlOn(bool flagControl)
{
    return flagControl == true;
}

bool isControlOff(bool flagControl)
{
    return flagControl == false;
}
