#ifndef __MENU_H
#define __MENU_H
void menu_control(uint8_t key);
char* get_current_menu_path(void);
void update_Direction(uint16_t val);
void update_Speed(uint16_t val);
#endif
