#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "stdio.h"
#include "BT_Control.h"
#include "Radrr.h"
#define W 17 //11
#define S 34 //22
#define A 51 //33
#define D 68 //44
#define Q 85 //55
#define Mode_Change 102 //66

#define UPDATE 7
#define ADD 1 
#define REDUCE 2 
#define FORWARD 3
#define BACKWORD4
#define LEFT 5
#define RIGHT 6

#define MAX_STACK 10
extern uint16_t Speed;
extern uint16_t Distance;


typedef struct Menu_Item
{
    char title[32];
    struct Menu* next_menu;
    int val;
    int canmod;
}Menu_Item;

typedef struct Menu
{
    char title[32];
    uint16_t item_num;
    Menu_Item items[10];
}Menu;

typedef struct {
    Menu* menu;    
    uint16_t pointer;    
} MenuHistory;

MenuHistory menu_stack[MAX_STACK];  
int8_t stack_top = -1;                 

// 全局变量，用于跟踪当前状态
static Menu* current_menu = NULL;
static uint8_t pointer = 0;
static uint8_t mode = 0;

void save_menu_state(Menu* menu, uint8_t pointer) {
    if (stack_top < MAX_STACK - 1) {
        stack_top++;
        menu_stack[stack_top].menu = menu;
        menu_stack[stack_top].pointer = pointer;
    }
}

MenuHistory restore_menu_state() {
    MenuHistory result = {NULL, 0};
    if (stack_top >= 0) {
        result.menu = menu_stack[stack_top].menu;
        result.pointer = menu_stack[stack_top].pointer;
        stack_top--;
    }
    return result;
}

uint8_t can_go_back() {
    return (stack_top >= 0);
}

// 修正后的移动函数
uint8_t down(uint8_t now_pos, uint8_t length){
    if (now_pos == length - 1) {
        return 0;  // 到达底部，回到顶部
    } else {
        return now_pos + 1;  // 正常向下
    }
}

uint8_t up(uint8_t now_pos, uint8_t length){
    if (now_pos == 0) {
        return length - 1;  // 到达顶部，回到底部
    } else {
        return now_pos - 1;  // 正常向上
    }
}

uint8_t display(Menu* menu, uint8_t pointer, uint8_t mode){
    OLED_Clear();
    if(mode==0){
        OLED_ShowString(1,1,"[0]");
    }
    else if(mode==1){
        OLED_ShowString(1,1,"[1]");
    }
    OLED_ShowString(1,4,menu->title);
    for(uint8_t i=0; i < menu->item_num; ++i){
        if (i==pointer){
            OLED_ShowString(i+2,1,"->");
            OLED_ShowString(i+2,3,menu->items[i].title);
			if(menu->items[i].canmod==0 && menu->items[i].val==5){OLED_ShowNum(i+2,14,Speed,3);}
			if(menu->items[i].canmod==0 && menu->items[i].val==6){OLED_ShowNum(i+2,14,Distance,3);}
			
        }
        else{
            OLED_ShowString(i+2,1,"  ");  
            OLED_ShowString(i+2,3,menu->items[i].title);
			if(menu->items[i].canmod==0 && menu->items[i].val==5){OLED_ShowNum(i+2,14,Speed,3);}
        }
    }
    return 0;
}

//菜单逻辑声明
static Menu Blue_Tooth;
static Menu Explore;
static Menu Line_Patrol;
static Menu main_menu;

static Menu Line_Patrol = {
    .title = "Line Patrol",
    .item_num = 1,
    .items = {
        {"Start", NULL, 7, 0}
    }
};

static Menu Explore = {
    .title = "Explore",
    .item_num = 1,
    .items = {
        {"Distance", NULL, 6, 0},
    }
};

static Menu Blue_Tooth = {
    .title = "BT Control",
    .item_num = 1,
    .items = {
        {"Speed", NULL,5,0},
    }
};

static Menu main_menu = {
    .title = "Main Menu",
    .item_num = 3,
    .items = {
        {"Line",    &Line_Patrol, 1, 2},
        {"Explore", &Explore,     1, 2},
        {"Bluetooth", &Blue_Tooth,  1, 2}
    }
};

void menu_control(uint8_t key){
    static uint8_t initialized = 0;
    if (!initialized) {
        OLED_Init();
        current_menu = &main_menu;
        pointer = 0;
        mode = 0;
        display(current_menu, pointer, mode);
        initialized = 1;
        return;
    }

    else if(key == W){  // 向上移动
        pointer = up(pointer, current_menu->item_num);
        display(current_menu, pointer, mode);
    }
    
    else if(key == S){  // 向下移动
        pointer = down(pointer, current_menu->item_num);
        display(current_menu, pointer, mode);
    }
    
    else if(key == A){  // 选择/进入
        if(current_menu->items[pointer].canmod == 2){  // 可以进入子菜单
            // 保存当前状态
            save_menu_state(current_menu, pointer);
            // 进入子菜单
            current_menu = current_menu->items[pointer].next_menu;
            pointer = 0;  // 重置指针到子菜单第一项
            mode = 0;     // 进入新菜单时重置为普通模式
            display(current_menu, pointer, mode);
        }
        else if(current_menu->items[pointer].canmod == 1){  // 可以修改数值
            mode = !mode;  // 切换编辑模式
            display(current_menu, pointer, mode);
        }
    }
    
    else if(key == D){  // 返回
        if(can_go_back()){  // 如果可以返回上级菜单
            MenuHistory prev = restore_menu_state();
            if(prev.menu != NULL){
                current_menu = prev.menu;
                pointer = prev.pointer;
                mode = 0;  // 返回时重置为普通模式
                display(current_menu, pointer, mode);
            }
        }
    }
    
    else if(key == Mode_Change){  // 模式切换 - 修改逻辑：只有当前项目可修改时才能切换模式
        if(current_menu->items[pointer].canmod == 1){  // 只有可修改的项目才能切换编辑模式
            mode = !mode;
            display(current_menu, pointer, mode);
        }
    }
	else if(key == UPDATE){
		display(current_menu, pointer, mode);
	}
}

// 获取当前菜单选项的完整路径
char* get_current_menu_path(void) {
    static char path[16];
    
    if (current_menu && pointer < current_menu->item_num) {
        snprintf(path, sizeof(path), "%d", current_menu->items[pointer].val);
        return path;
    }
    return "Invalid";
}



