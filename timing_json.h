#pragma once
#include "uxmotion.h"

/* Writes the shared timingFunctions array. Returns the number of curves. */
int ux_write_timing_catalog(FILE *file, HTHEME timing);
