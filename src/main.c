#include <stdio.h>
#include <unistd.h>

#include "cli_args.h"
#include "timer.h"

static const char *phase_name(TimerPhase phase) {
  if (phase == TIMER_PHASE_FOCUS) {
    return "Focus";
  }
  if (phase == TIMER_PHASE_SHORT_BREAK) {
    return "Short break";
  }
  if (phase == TIMER_PHASE_LONG_BREAK) {
    return "Long break";
  }
  return "Complete";
}

static void print_status(const TimerConfig *config, const TimerState *state) {
  int minutes = 0;
  int seconds = 0;
  if (state->phase == TIMER_PHASE_COMPLETE) {
    printf("Session complete after %d cycle(s).\n", config->max_cycle);
    return;
  }

  minutes = state->remaining_seconds / 60;
  seconds = state->remaining_seconds % 60;
  printf("%s (cycle %d/%d): %02d:%02d remaining\n", phase_name(state->phase),
         state->cycle, config->max_cycle, minutes, seconds);
}

int main(int argc, char **argv) {
  int show_help = 0;
  TimerConfig config;
  TimerState state;

  if (!cli_parse_args(argc, argv, &config, &show_help)) {
    fprintf(stderr, "Invalid arguments. Use --help for usage.\n");
    return 2;
  }

  if (show_help) {
    cli_print_help(argv[0]);
    return 0;
  }

  if (!timer_validate_config(&config)) {
    fprintf(stderr, "Invalid timer configuration.\n");
    return 2;
  }

  timer_init(&config, &state);
  print_status(&config, &state);

  while (state.phase != TIMER_PHASE_COMPLETE) {
    if (state.remaining_seconds > 0) {
      sleep(1);
    }
    if (!timer_step(&config, &state)) {
      break;
    }
    print_status(&config, &state);
  }

  print_status(&config, &state);
  return 0;
}
