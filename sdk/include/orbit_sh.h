#pragma once

#include <stddef.h>
#include <stdint.h>

// Orbit as sh (docs/peos_native_toolchain_plan.md, section 16, phase 8,
// question 8): the part of the shell language the build of PeOS uses and
// scripts usually do, with no fork. Pipes, $( ), ( ), if, for, while, case,
// functions, redirections, here-documents, variables and their ${ }
// forms, $(( )), globbing, set -e/-u/-x, trap ... EXIT. ( ) and $( ) run in
// Orbit itself, with the state put back afterwards; the parts of a
// pipeline that are not programs run in another Orbit, handed the state as
// text.
//
//   orbit_sh_main(argc, argv): sh [-eux] [-c text [name [arg...]]]
//                              sh [-eux] script [arg...]
//                              sh (the script on the standard input)
// Returns the exit status.
int orbit_sh_main(int argc, char **argv);

// One of the shell's own commands as a program: /bin/echo, /bin/printf and
// /bin/test, for who starts a program with no shell (Perl's `echo x`, xargs,
// find -exec). name is the command, whatever argv[0] says. Its exit status.
int orbit_sh_command(const char *name, int argc, char **argv);

// Where this program is, for the other Orbits of a pipeline (/bin/orbit
// when not said; the host's test tool says its own).
void orbit_sh_set_self(const char *path);

// test -ef: are the two paths the same file. The host's test tool has its
// own (the numbers the host gives its files).
int orbit_sh_same_file(const char *a, const char *b);
// A file of the PATH that may be run: every one in PeOS, on the host those
// with the mark.
int orbit_sh_can_run(const char *path);

// The Terminal (/bin/orbit with no words): one interpreter for all its
// lines, so variables, functions and options stay from one line to the
// next. input_fd is what is typed: a program reading it gets a pipe Orbit
// feeds while it waits, and Ctrl+C there ends the programs running.
void orbit_sh_interactive_init(int64_t input_fd);
// One line of the Terminal: its status; *exit_requested when it was exit.
int orbit_sh_run_line(const char *line, int *exit_requested);

// What a person types to a program running in the Terminal: shown and
// edited like Orbit's own line (orbit_line: Backspace, arrows, these lines'
// history), sent to feed whole, with its \n, on Enter. Returns
// ORBIT_KEYS_STOP for a Ctrl+C (the caller ends the programs) and
// ORBIT_KEYS_EOF for a Ctrl+D on an empty line (the caller closes feed: the
// end of the program's input). orbit_sh_keys_begin: a new program, a new line.
#define ORBIT_KEYS_STOP 0x1
#define ORBIT_KEYS_EOF  0x2
void orbit_sh_keys_begin(void);
int orbit_sh_pass_keys(int64_t feed, const char *buf, size_t n);
