#ifndef DEBUG_H
#define DEGUG_H

extern unsigned int gcl_program_verbosity_level;

void debug_printf(unsigned int verbosity_level, const char* format, ...);

#endif