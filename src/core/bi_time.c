/*
 * Timing based on the EE cycle counter (cpu_ticks()).
 */
#include <timer.h>

#include "bi_time.h"

void bi_time_init(void)
{
    /* Reading the counter initialises nothing; kept for a symmetric API. */
    (void)cpu_ticks();
}

u32 bi_time_ticks(void)
{
    return cpu_ticks();
}

float bi_time_seconds(u32 start_ticks, u32 end_ticks)
{
    u32 delta = end_ticks - start_ticks;
    return (float)delta / (float)BI_EE_CLOCK_HZ;
}
