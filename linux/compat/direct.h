#pragma once

// Linux has no <direct.h>; the WIArchive code only needs it for _mkdir etc.
#include <sys/stat.h>
#include <unistd.h>
