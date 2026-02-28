#include <assert.h>
#include <stdio.h>

#include "cli_args.h"

static void test_defaults_are_applied(void) {
  char *argv[] = {"kaizen"};
  TimerConfig config;
  int show_help = 0;

  assert(cli_parse_args(1, argv, &config, &show_help) == 1);
  assert(show_help == 0);
  assert(config.max_cycle == 2);
  assert(config.focus_minutes == 25);
  assert(config.short_break == 5);
  assert(config.long_break == 15);
  assert(config.cycles_before_long == 3);
}

static void test_overrides_are_parsed(void) {
  char *argv[] = {"kaizen", "--cycles", "4", "--focus", "30", "--short-break",
                  "3",      "--long-break", "20", "--long-every", "2"};
  TimerConfig config;
  int show_help = 0;

  assert(cli_parse_args(11, argv, &config, &show_help) == 1);
  assert(show_help == 0);
  assert(config.max_cycle == 4);
  assert(config.focus_minutes == 30);
  assert(config.short_break == 3);
  assert(config.long_break == 20);
  assert(config.cycles_before_long == 2);
}

static void test_invalid_values_are_rejected(void) {
  char *bad_cycles[] = {"kaizen", "--cycles", "0"};
  char *bad_focus[] = {"kaizen", "--focus", "-1"};
  char *bad_long_every[] = {"kaizen", "--long-every", "abc"};
  char *missing_value[] = {"kaizen", "--long-break"};
  char *unknown_flag[] = {"kaizen", "--unknown", "5"};
  TimerConfig config;
  int show_help = 0;

  assert(cli_parse_args(3, bad_cycles, &config, &show_help) == 0);
  assert(cli_parse_args(3, bad_focus, &config, &show_help) == 0);
  assert(cli_parse_args(3, bad_long_every, &config, &show_help) == 0);
  assert(cli_parse_args(2, missing_value, &config, &show_help) == 0);
  assert(cli_parse_args(3, unknown_flag, &config, &show_help) == 0);
}

static void test_help_mode_is_supported(void) {
  char *argv[] = {"kaizen", "--help"};
  TimerConfig config;
  int show_help = 0;

  assert(cli_parse_args(2, argv, &config, &show_help) == 1);
  assert(show_help == 1);
}

int main(void) {
  test_defaults_are_applied();
  test_overrides_are_parsed();
  test_invalid_values_are_rejected();
  test_help_mode_is_supported();

  printf("cli_args_test: all tests passed\n");
  return 0;
}
