#ifndef INCLUDE_COMMON_H
#define INCLUDE_COMMON_H

#include <fstream.h>
#include <string.h>
#include "libbz2/bzlib.h"

extern unsigned long calculateCrc(FILE *file, unsigned long bytes);
extern void makeDirectories(char *path);

#endif /* INCLUDE_COMMON_H */

