#include "timer.h"

int timer_validate_config(const TimerConfig *config) {
  if (config == 0) {
    return 0;
  }
  if (config->focus_minutes < 0 || config->short_break < 0 ||
      config->long_break < 0) {
    return 0;
  }
  if (config->cycles_before_long <= 0 || config->max_cycle <= 0) {
    return 0;
  }
  return 1;
}

void timer_init(const TimerConfig *config, TimerState *state) {
  if (state == 0) {
    return;
  }
  if (!timer_validate_config(config)) {
    state->cycle = 0;
    state->remaining_seconds = 0;
    state->phase = TIMER_PHASE_COMPLETE;
    return;
  }
  state->cycle = 1;
  state->remaining_seconds = config->focus_minutes * 60;
  state->phase = TIMER_PHASE_FOCUS;
}

int timer_step(const TimerConfig *config, TimerState *state) {
  if (!timer_validate_config(config) || state == 0) {
    return 0;
  }
  if (state->phase == TIMER_PHASE_COMPLETE) {
    return 0;
  }

  if (state->remaining_seconds > 0) {
    state->remaining_seconds -= 1;
    if (state->remaining_seconds > 0) {
      return 1;
    }
  }

  while (state->phase != TIMER_PHASE_COMPLETE &&
         state->remaining_seconds == 0) {
    if (state->phase == TIMER_PHASE_FOCUS) {
      if (state->cycle >= config->max_cycle) {
        state->phase = TIMER_PHASE_COMPLETE;
        return 0;
      }

      if (state->cycle % config->cycles_before_long == 0) {
        state->phase = TIMER_PHASE_LONG_BREAK;
        state->remaining_seconds = config->long_break * 60;
      } else {
        state->phase = TIMER_PHASE_SHORT_BREAK;
        state->remaining_seconds = config->short_break * 60;
      }
      if (state->remaining_seconds > 0) {
        return 1;
      }
      continue;
    }

    if (state->phase == TIMER_PHASE_SHORT_BREAK ||
        state->phase == TIMER_PHASE_LONG_BREAK) {
      state->cycle += 1;
      state->phase = TIMER_PHASE_FOCUS;
      state->remaining_seconds = config->focus_minutes * 60;
      if (state->remaining_seconds > 0) {
        return 1;
      }
      continue;
    }

    return 0;
  }

  return state->phase != TIMER_PHASE_COMPLETE;
}
