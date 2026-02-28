#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cli_args.h"

static int parse_int(const char *raw, int *value_out) {
  char *end_ptr = 0;
  long value = 0;

  if (raw == 0 || value_out == 0) {
    return 0;
  }

  errno = 0;
  value = strtol(raw, &end_ptr, 10);
  if (errno != 0 || end_ptr == raw || *end_ptr != '\0') {
    return 0;
  }
  if (value < INT_MIN || value > INT_MAX) {
    return 0;
  }

  *value_out = (int)value;
  return 1;
}

static void set_defaults(TimerConfig *config) {
  config->focus_minutes = 25;
  config->short_break = 5;
  config->long_break = 15;
  config->cycles_before_long = 3;
  config->max_cycle = 2;
}

static int assign_value(const char *flag, const char *raw_value,
                        TimerConfig *config) {
  int parsed_value = 0;
  if (!parse_int(raw_value, &parsed_value)) {
    return 0;
  }

  if (strcmp(flag, "--cycles") == 0) {
    config->max_cycle = parsed_value;
    return 1;
  }
  if (strcmp(flag, "--focus") == 0) {
    config->focus_minutes = parsed_value;
    return 1;
  }
  if (strcmp(flag, "--short-break") == 0) {
    config->short_break = parsed_value;
    return 1;
  }
  if (strcmp(flag, "--long-break") == 0) {
    config->long_break = parsed_value;
    return 1;
  }
  if (strcmp(flag, "--long-every") == 0) {
    config->cycles_before_long = parsed_value;
    return 1;
  }

  return 0;
}

int cli_parse_args(int argc, char **argv, TimerConfig *config, int *show_help) {
  int i = 0;
  if (config == 0 || show_help == 0) {
    return 0;
  }

  set_defaults(config);
  *show_help = 0;

  for (i = 1; i < argc; i++) {
    const char *arg = argv[i];

    if (strcmp(arg, "--help") == 0) {
      *show_help = 1;
      return 1;
    }

    if (strcmp(arg, "--cycles") == 0 || strcmp(arg, "--focus") == 0 ||
        strcmp(arg, "--short-break") == 0 || strcmp(arg, "--long-break") == 0 ||
        strcmp(arg, "--long-every") == 0) {
      if (i + 1 >= argc) {
        return 0;
      }
      if (!assign_value(arg, argv[i + 1], config)) {
        return 0;
      }
      i += 1;
      continue;
    }

    return 0;
  }

  if (!timer_validate_config(config)) {
    return 0;
  }

  return 1;
}

void cli_print_help(const char *prog_name) {
  const char *name = prog_name;
  if (name == 0 || *name == '\0') {
    name = "kaizen";
  }

  printf("Usage: %s [options]\n", name);
  printf("Options:\n");
  printf("  --cycles <n>       Number of focus cycles (default: 2)\n");
  printf("  --focus <minutes>  Focus duration in minutes (default: 25)\n");
  printf("  --short-break <m>  Short break minutes (default: 5)\n");
  printf("  --long-break <m>   Long break minutes (default: 15)\n");
  printf("  --long-every <n>   Long break every N cycles (default: 3)\n");
  printf("  --help             Show this help\n");
}
