#pragma once

#include "ff.h"

#define MAX_FILES_COUNT 10
#define MAX_FILE_PATH_LENGTH 128


typedef struct file_chain
{
    uint8_t file_path[MAX_FILE_PATH_LENGTH];
    struct file_chain *prev_file;
    struct file_chain *next_file;
} file_chain_t;


typedef struct {
    char files[MAX_FILES_COUNT][MAX_FILE_PATH_LENGTH + 1];
    int count;
} Files;

typedef enum
{
    COPY_OK,
    COPY_IN_PROGRESS,
    COPY_ERR
} copy_status_t;

#ifdef __cplusplus
 extern "C" {
#endif

void FindWavFiles(const char *path, Files *files);
FRESULT FindFilesInDir(const char *path, Files *files);

FRESULT copy_file_between_drives(const char* src_path, const char* dst_path);


copy_status_t get_copy_status(void);

float get_copy_progress(void);

#ifdef __cplusplus
}
#endif