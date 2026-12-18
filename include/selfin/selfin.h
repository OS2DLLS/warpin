#ifndef INCLUDE_SELFIN_H
#define INCLUDE_SELFIN_H

#define SELFIN_OK       0   /* Everything went fine, application is installed, there is peace in the world, and I have a cold beer in my hand a hot summer day. */
#define SELFIN_CORRUPT  1   /* CRC check of the installation file failed, the file is very much corrupted. */

int selfinstall(char *filename, char *installPath);

#endif /* INCLUDE_SELFIN_H */

