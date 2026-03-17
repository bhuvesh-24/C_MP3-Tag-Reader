#ifndef MP3_H
#define MP3_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Frame IDs we will support
#define TITLE   "TIT2"
#define ARTIST  "TPE1"
#define ALBUM   "TALB"
#define YEAR    "TYER"
#define COMPOSER "TCOM"
#define CONTENT   "TCON"  

// Functions
void display_help();
void view_tags(const char *filename);
void edit_tag(const char *filename, const char *frameID, const char *newValue);

#endif
