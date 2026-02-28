#include <assert.h>
#include <stdio.h>

#include "timer.h"

static TimerConfig make_config(void) {
  TimerConfig config;
  config.focus_minutes = 1;
  config.short_break = 2;
  config.long_break = 3;
  config.cycles_before_long = 3;
  config.max_cycle = 4;
  return config;
}

static void test_timer_init_sets_expected_state(void) {
  TimerConfig config = make_config();
  TimerState state;

  timer_init(&config, &state);

  assert(state.phase == TIMER_PHASE_FOCUS);
  assert(state.cycle == 1);
  assert(state.remaining_seconds == 60);
}

static void test_timer_step_decrements_by_one_second(void) {
  TimerConfig config = make_config();
  TimerState state;

  timer_init(&config, &state);
  assert(timer_step(&config, &state) == 1);
  assert(state.phase == TIMER_PHASE_FOCUS);
  assert(state.remaining_seconds == 59);
}

static void test_focus_completion_transitions_to_short_break(void) {
  TimerConfig config = make_config();
  TimerState state;

  timer_init(&config, &state);
  state.remaining_seconds = 1;

  assert(timer_step(&config, &state) == 1);
  assert(state.phase == TIMER_PHASE_SHORT_BREAK);
  assert(state.cycle == 1);
  assert(state.remaining_seconds == 120);
}

static void test_focus_completion_transitions_to_long_break(void) {
  TimerConfig config = make_config();
  TimerState state;

  timer_init(&config, &state);
  state.cycle = 3;
  state.phase = TIMER_PHASE_FOCUS;
  state.remaining_seconds = 1;

  assert(timer_step(&config, &state) == 1);
  assert(state.phase == TIMER_PHASE_LONG_BREAK);
  assert(state.cycle == 3);
  assert(state.remaining_seconds == 180);
}

static void test_break_completion_returns_to_next_focus_cycle(void) {
  TimerConfig config = make_config();
  TimerState state;

  timer_init(&config, &state);
  state.phase = TIMER_PHASE_SHORT_BREAK;
  state.cycle = 1;
  state.remaining_seconds = 1;

  assert(timer_step(&config, &state) == 1);
  assert(state.phase == TIMER_PHASE_FOCUS);
  assert(state.cycle == 2);
  assert(state.remaining_seconds == 60);
}

static void test_last_focus_cycle_skips_final_break(void) {
  TimerConfig config = make_config();
  TimerState state;

  config.max_cycle = 2;
  timer_init(&config, &state);
  state.phase = TIMER_PHASE_FOCUS;
  state.cycle = 2;
  state.remaining_seconds = 1;

  assert(timer_step(&config, &state) == 0);
  assert(state.phase == TIMER_PHASE_COMPLETE);
  assert(state.remaining_seconds == 0);
}

static void test_timer_step_after_complete_stays_stopped(void) {
  TimerConfig config = make_config();
  TimerState state;

  state.phase = TIMER_PHASE_COMPLETE;
  state.cycle = 4;
  state.remaining_seconds = 0;

  assert(timer_step(&config, &state) == 0);
  assert(state.phase == TIMER_PHASE_COMPLETE);
  assert(state.cycle == 4);
  assert(state.remaining_seconds == 0);
}

static void test_timer_validate_config_rejects_invalid_values(void) {
  TimerConfig config = make_config();

  assert(timer_validate_config(&config) == 1);

  config.cycles_before_long = 0;
  assert(timer_validate_config(&config) == 0);

  config = make_config();
  config.max_cycle = 0;
  assert(timer_validate_config(&config) == 0);

  config = make_config();
  config.focus_minutes = -1;
  assert(timer_validate_config(&config) == 0);

  config = make_config();
  config.short_break = -1;
  assert(timer_validate_config(&config) == 0);

  config = make_config();
  config.long_break = -1;
  assert(timer_validate_config(&config) == 0);
}

int main(void) {
  test_timer_init_sets_expected_state();
  test_timer_step_decrements_by_one_second();
  test_focus_completion_transitions_to_short_break();
  test_focus_completion_transitions_to_long_break();
  test_break_completion_returns_to_next_focus_cycle();
  test_last_focus_cycle_skips_final_break();
  test_timer_step_after_complete_stays_stopped();
  test_timer_validate_config_rejects_invalid_values();

  printf("timer_test: all tests passed\n");
  return 0;
}
