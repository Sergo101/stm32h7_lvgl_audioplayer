#ifndef AUDIO_FILE_H
#define AUDIO_FILE_H

#include "stdint.h"
#include "stdbool.h"
#include "ff.h"

FRESULT find_next_audio(char* path_to_current, uint16_t maxpathsize);
bool is_wav_file(char* name, uint16_t maxsize);
#endif