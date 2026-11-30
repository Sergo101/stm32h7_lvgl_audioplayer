#include "explorer.h"
#include "ff.h"

#define THEME_BG_RGB        0xF4F6F9U        /* also the tint of the cover backdrops */
#define COLOR_BG            lv_color_hex(THEME_BG_RGB)
#define COLOR_PANEL lv_color_white()         /*browser area*/

DIR expplored_dir;
FILINFO file_info;

static lv_style_t style_table;
void explorer_style_init(void)
{
  lv_style_init(&style_table);
  lv_style_set_bg_opa(&style_table, LV_OPA_COVER);
  lv_style_set_bg_color(&style_table, COLOR_PANEL);
  lv_style_set_pad_all(&style_table, 0);
  lv_style_set_radius(&style_table, 0);
  lv_style_set_border_width(&style_table, 0);
}

lv_obj_t *explorer_screen_create (void)
{
  lv_obj_t *scr = lv_obj_create(NULL);
  lv_obj_set_style_bg_color(scr, COLOR_BG, 0);
  lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
  lv_obj_set_scrollable(scr, false);

  lv_obj_t *file_table = lv_table_create(scr);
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

  uint32_t row = 0;
  lv_table_set_cell_value(file_table, row, 0, LV_SYMBOL_LEFT);
  lv_table_set_cell_value(file_table, row, 1, "..");
  row++;

  FRESULT res = f_opendir(&expplored_dir, "SD:/");
  if (res == FR_OK) 
  {
    do
    {
      res = f_readdir(&expplored_dir, &file_info);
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
      else
      {
        lv_table_set_cell_value(file_table, row, 0, LV_SYMBOL_FILE);
      }
      lv_table_set_cell_value(file_table, row, 1, file_info.fname);
      row++;
    } while (1);
  }

    // /*lv_fs_dir_read prefixes directory names with '/'; an empty name ends the list*/
    // char fn[LV_FS_MAX_PATH_LENGTH];
    // lv_fs_res_t res;
    // while((res = lv_fs_dir_read(&dir, fn, sizeof(fn))) == LV_FS_RES_OK && fn[0] != '\0') {
    //     bool is_dir = fn[0] == '/';
    //     const char * name = is_dir ? fn + 1 : fn;
    //     lv_table_set_cell_value(browser_table, row, 0, is_dir ? LV_SYMBOL_DIRECTORY : LV_SYMBOL_FILE);
    //     lv_table_set_cell_value(browser_table, row, 1, name);
    //     row++;
    // }

    // if(res != LV_FS_RES_OK) LV_LOG_WARN("Reading %s failed, the listing is incomplete", path);

    // lv_fs_dir_close(&dir);

  return scr;
}