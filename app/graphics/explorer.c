#include "explorer.h"
#include "main_screen.h"
#include "ff.h"

#include "audio_file.h"
#include "audio.h"
#include "main.h"

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

#include <string.h>

#define THEME_BG_RGB        0xF4F6F9U        /* also the tint of the cover backdrops */
#define COLOR_BG            lv_color_hex(THEME_BG_RGB)
#define COLOR_PANEL         lv_color_white()         /*browser area*/
#define MAX_PATH_SIZE       1024

DIR explored_dir;
FILINFO file_info;

volatile FRESULT expres;
extern SemaphoreHandle_t xSemaphore_sdcard;

char curr_path[MAX_PATH_SIZE];
char test_path[MAX_PATH_SIZE];

static lv_style_t style_table;
static lv_style_t style_header;
static lv_style_t style_panel;    /*white browser area*/

static lv_obj_t *file_table;
static lv_obj_t *path_label;

static void open_folder(char *path);

void explorer_style_init(void)
{
  lv_style_init(&style_panel);
  lv_style_set_bg_opa(&style_panel, LV_OPA_COVER);
  lv_style_set_bg_color(&style_panel, COLOR_PANEL);
  lv_style_set_pad_all(&style_panel, 0);
  lv_style_set_pad_gap(&style_panel, 0);
  lv_style_set_radius(&style_panel, 0);
  lv_style_set_border_width(&style_panel, 0);
  
  /*Path header above the table*/
  lv_style_init(&style_header);
  lv_style_set_bg_opa(&style_header, LV_OPA_COVER);
  lv_style_set_bg_color(&style_header, COLOR_PANEL);
  lv_style_set_text_color(&style_header, lv_palette_darken(LV_PALETTE_GREY, 4));
  lv_style_set_pad_all(&style_header, 6);
  lv_style_set_radius(&style_header, 0);
  lv_style_set_border_width(&style_header, 1);
  lv_style_set_border_color(&style_header, lv_palette_lighten(LV_PALETTE_GREY, 1));
  lv_style_set_border_side(&style_header, LV_BORDER_SIDE_BOTTOM);

  lv_style_init(&style_table);
  lv_style_set_bg_opa(&style_table, LV_OPA_COVER);
  lv_style_set_bg_color(&style_table, COLOR_PANEL);
  lv_style_set_pad_all(&style_table, 0);
  lv_style_set_radius(&style_table, 0);
  lv_style_set_border_width(&style_table, 0);
}

static void table_event(lv_event_t * e)
{
  LV_UNUSED(e);
  uint32_t row, col;
  char *slash;
  lv_table_get_selected_cell(file_table, &row, &col);
  if(row == LV_TABLE_CELL_NONE) return;
  
  const char * icon = lv_table_get_cell_value(file_table, row, 0);
  const char * name = lv_table_get_cell_value(file_table, row, 1);
  
  if(strcmp(name, "..") == 0) 
  {
    // pathlen = strlen(curr_path);
    if(strcmp(curr_path, "SD:/") == 0)
    {
      goto_screen(0);
    }
    else
    {
      slash = strrchr(curr_path, '/');
      slash[0] = '\0';
      slash = strrchr(curr_path, '/');
      slash[1] = '\0';

      open_folder(curr_path);
    }
    return;
  }
  
  // char child[LV_FS_MAX_PATH_LENGTH];
  // if(!path_join(child, sizeof(child), browser_path, name)) {
  //   LV_LOG_WARN("Path of %s is too long", name);
  //   return;
  // }

  /*Only folders can be opened; clicking a file just logs it*/
  if(strcmp(icon, LV_SYMBOL_DIRECTORY) == 0) 
  {
    strncat(curr_path, name, MAX_PATH_SIZE - strlen(curr_path));
    strncat(curr_path, "/", MAX_PATH_SIZE - strlen(curr_path));
    // LV_LOG_USER("Selected file: %s", child);
    open_folder(curr_path);
    return;
  }
  else if(strcmp(icon, LV_SYMBOL_FILE) == 0) 
  {
    strncpy(test_path, curr_path, MAX_PATH_SIZE);
    strncat(test_path, name, MAX_PATH_SIZE - strlen(test_path));
    xSemaphoreTake(xSemaphore_sdcard, portMAX_DELAY);
    expres = find_next_audio(test_path, MAX_PATH_SIZE);
    xSemaphoreGive(xSemaphore_sdcard);
    __NOP();
    return;
  }
  else if(strcmp(icon, LV_SYMBOL_AUDIO) == 0) 
  {
    strncpy(test_path, curr_path, MAX_PATH_SIZE);
    strncat(test_path, name, MAX_PATH_SIZE - strlen(test_path));
    // expres = find_next_audio(test_path, MAX_PATH_SIZE);
    PlayAudioByFilename(test_path);
    __NOP();
    return;
  }
  
}

static void open_folder(char *path)
{
  uint32_t row = 1;
  
  xSemaphoreTake(xSemaphore_sdcard, portMAX_DELAY);
  FRESULT res = f_opendir(&explored_dir, path);
  lv_label_set_text(path_label, path);
  lv_table_set_row_count(file_table, 0);
  
  lv_table_set_cell_value(file_table, 0, 0, LV_SYMBOL_LEFT);
  lv_table_set_cell_value(file_table, 0, 1, "..");

  if (res == FR_OK) 
  {
    do
    {
      res = f_readdir(&explored_dir, &file_info);
      if (res != FR_OK) 
      {
        break;
      }
      /* code */
      if (file_info.fname[0] == '\0') 
      {
        break;
      }

      if (file_info.fattrib & AM_DIR)
      {
        lv_table_set_cell_value(file_table, row, 0, LV_SYMBOL_DIRECTORY);
      }
      else if(is_wav_file(file_info.fname,FF_LFN_BUF))
      {
        lv_table_set_cell_value(file_table, row, 0, LV_SYMBOL_AUDIO);
      }
      else
      {
        lv_table_set_cell_value(file_table, row, 0, LV_SYMBOL_FILE);
      }

      lv_table_set_cell_value(file_table, row, 1, file_info.fname);
      row++;
    } while (1);
  }
  f_closedir(&explored_dir);
  
  xSemaphoreGive(xSemaphore_sdcard);
}

static void explorer_init_cb(lv_event_t * e)
{
  strncpy(curr_path, "SD:/", MAX_PATH_SIZE);
  open_folder(curr_path);
}

lv_obj_t *explorer_screen_create (void)
{
  lv_obj_t *scr = lv_obj_create(NULL);
  lv_obj_set_style_bg_color(scr, COLOR_BG, 0);
  lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
  lv_obj_set_scrollable(scr, false);

  /*Browser area: path header above the file table*/
  lv_obj_t * browser = lv_obj_create(scr);
  lv_obj_set_height(browser, lv_pct(100));
  lv_obj_set_width(browser, lv_pct(100));
  lv_obj_set_flex_grow(browser, 1);
  lv_obj_set_flex_flow(browser, LV_FLEX_FLOW_COLUMN);
  lv_obj_add_style(browser, &style_panel, 0);

  path_label = lv_label_create(browser);
  lv_obj_set_width(path_label, lv_pct(100));
  lv_label_set_long_mode(path_label, LV_LABEL_LONG_MODE_DOTS);
  lv_obj_add_style(path_label, &style_header, 0);

  file_table = lv_table_create(browser);
  lv_obj_set_width(file_table, lv_pct(100));
  lv_obj_set_flex_grow(file_table, 1);
  lv_obj_add_style(file_table, &style_table, 0);
  /*Tighten the cell padding; the theme default is large enough to clip the icon*/
  lv_obj_set_style_pad_hor(file_table, 6, LV_PART_ITEMS);
  lv_obj_set_style_pad_ver(file_table, 8, LV_PART_ITEMS);

  /*Icon column fits a symbol; name column fills the rest of the browser area*/
  int32_t icon_col = 30;
  int32_t name_col = lv_display_get_horizontal_resolution(lv_display_get_default()) - 100 - icon_col - 16;
  lv_table_set_column_count(file_table, 2);
  lv_table_set_column_width(file_table, 0, icon_col);
  lv_table_set_column_width(file_table, 1, name_col);
  // lv_obj_add_event_cb(file_table, table_event, LV_EVENT_VALUE_CHANGED, NULL);

  lv_obj_add_event_cb(scr, explorer_init_cb, LV_EVENT_SCREEN_LOADED, NULL);
  lv_obj_add_event_cb(file_table, table_event, LV_EVENT_VALUE_CHANGED, NULL);

  return scr;
}