/*
 * Frame / wall clock helpers.
 */
#ifndef BI_TIME_H
#define BI_TIME_H

#include <tamtypes.h>

/* EE core clock the COP0 tick counter runs at. */
#define BI_EE_CLOCK_HZ 294912000u

void bi_time_init(void);
u32 bi_time_ticks(void);

/* Seconds between two tick snapshots; safe across the 32-bit tick wrap. */
float bi_time_seconds(u32 start_ticks, u32 end_ticks);

#endif /* BI_TIME_H */
