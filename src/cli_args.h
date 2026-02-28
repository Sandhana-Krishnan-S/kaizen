#ifndef CLI_ARGS_H
#define CLI_ARGS_H

#include "timer.h"

int cli_parse_args(int argc, char **argv, TimerConfig *config, int *show_help);
void cli_print_help(const char *prog_name);

#endif
