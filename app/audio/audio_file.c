#include "audio_file.h"
#include "string.h"

#define FILENAME_EXTENSION  ".wav"
#define FILENAME_EXTENSION_SIZE  (sizeof(FILENAME_EXTENSION) - 1)

DIR audio_dir;
FILINFO audiofile_info;
char file_name[128];

bool is_wav_file(char* name, uint16_t maxsize)
{
  bool res = false;
  size_t len = strlen(name);
  res = (len >= FILENAME_EXTENSION_SIZE && len <= maxsize && strcmp(&name[len - FILENAME_EXTENSION_SIZE], FILENAME_EXTENSION) == 0);
  return res;
}

FRESULT find_next_audio(char* path_to_current, uint16_t maxpathsize)
{
  
  char * slash = strrchr(path_to_current, '/');
  strncpy(file_name, &slash[1], 128);

  slash[0] = '\0';
  FRESULT res = f_opendir(&audio_dir, path_to_current);

  if (res == FR_OK) 
  {
    do
    {
      res = f_readdir(&audio_dir, &audiofile_info);
      if (res != FR_OK) 
      {
        break;
      }
      /* code */
      if (strcmp(audiofile_info.fname, file_name) == 0) 
      {
        break;
      }

      if (audiofile_info.fname[0] == '\0') 
      {
        break;
      }
    } while (1);
    if(audiofile_info.fname[0] != '\0')
    {
      do
      {
        res = f_readdir(&audio_dir, &audiofile_info);
        if (res != FR_OK) 
        {
          break;
        }
        /* code */
        if (is_wav_file(audiofile_info.fname, FF_LFN_BUF))
        {
          strncat(path_to_current, "/", maxpathsize - strlen(path_to_current));
          strncat(path_to_current, audiofile_info.fname, maxpathsize - strlen(path_to_current));
          return FR_OK;
        }

        if (audiofile_info.fname[0] == '\0') 
        {
          res = FR_INT_ERR;
          break;
        }
      } while (1);
    }
  }
  path_to_current[0] = '\0';
  return res;
}
