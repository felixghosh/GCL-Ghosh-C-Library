#include "gcl_debug.h"
#include <stdarg.h>
#include <stdio.h>

void debug_printf(unsigned int verbosity_level, const char* format, ...) {
    if(gcl_program_verbosity_level >= verbosity_level) {
        va_list args;
        va_start(args, format);
        vprintf(format, args);
        va_end(args);
    }
}