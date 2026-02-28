#ifndef TIMER_H
#define TIMER_H

typedef struct {
    int focus_minutes;
    int short_break;
    int long_break;
    int cycles_before_long;
    int max_cycle;
} TimerConfig;

typedef enum {
    TIMER_PHASE_FOCUS = 0,
    TIMER_PHASE_SHORT_BREAK,
    TIMER_PHASE_LONG_BREAK,
    TIMER_PHASE_COMPLETE
} TimerPhase;

typedef struct {
    int cycle;
    int remaining_seconds;
    TimerPhase phase;
} TimerState;

int timer_validate_config(const TimerConfig *config);
void timer_init(const TimerConfig *config, TimerState *state);
int timer_step(const TimerConfig *config, TimerState *state);

#endif
