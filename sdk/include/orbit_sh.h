#pragma once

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

// Where this program is, for the other Orbits of a pipeline (/bin/orbit
// when not said; the host's test tool says its own).
void orbit_sh_set_self(const char *path);
