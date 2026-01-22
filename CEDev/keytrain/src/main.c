#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <tice.h>
#include <keypadc.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <graphx.h>
#include <keypadc.h>

#define GFX_GREEN 0x06
#define GFX_RED 0xE8
#define GFX_BLACK 0x00
#define GFX_WHITE 0xFF
#define GFX_BLUE 0x19

typedef struct {
    char character;
    uint8_t group;
    uint8_t bit;
} KeyDef;

// List of numeric and operator keys
#define NUM_KEYS 16
const KeyDef keys[NUM_KEYS] = {
    {'0', 3, kb_0},
    {'1', 3, kb_1},
    {'2', 4, kb_2},
    {'3', 5, kb_3},
    {'4', 3, kb_4},
    {'5', 4, kb_5},
    {'6', 5, kb_6},
    {'7', 3, kb_7},
    {'8', 4, kb_8},
    {'9', 5, kb_9},
    {'.', 4, kb_DecPnt},
    {'+', 6, kb_Add},
    {'-', 6, kb_Sub},
    {'*', 6, kb_Mul},
    {'/', 6, kb_Div},
    {'^', 6, kb_Power} // Included for exponent practice
};

// Buffers
char target_str[20];
char input_str[20];

// Generates a random decimal number or simple expression
void generate_target() {
    int r = rand() % 100;
    int a = rand() % 1000;
    int b = rand() % 100;
    
    // 80% chance of pure decimal number
    if (r < 80) {
        sprintf(target_str, "%d.%02d", a, b);
    } 
    // 20% chance of using an operator (to practice those keys)
    else {
        const char ops[] = {'+', '-', '*', '/'};
        char op = ops[rand() % 4];
        sprintf(target_str, "%d%c%d", a, op, b);
    }
}

void draw_ui(int score, int wpm, const char *tgt, const char *inp, bool correct_flash) {
    // Background
    if (correct_flash) {
        gfx_FillScreen(GFX_GREEN); // Flash green on success
    } else {
        gfx_FillScreen(GFX_WHITE);
    }

    gfx_SetTextFGColor(GFX_BLACK);
    gfx_SetTextTransparentColor(GFX_WHITE);
    
    // Header
    gfx_SetTextScale(1, 1);
    gfx_PrintStringXY("NUMPAD TRAINER", 110, 10);
    
    // Stats
    gfx_SetTextXY(10, 220);
    gfx_PrintString("Score: ");
    gfx_PrintInt(score, 1);
    
    gfx_SetTextXY(200, 220);
    gfx_PrintString("Avg Time: ");
    gfx_PrintInt(wpm, 1);
    gfx_PrintString(" ms");

    // Target Display
    gfx_SetTextScale(2, 2);
    gfx_SetTextXY(10, 60);
    gfx_PrintString("Type this:");
    
    gfx_SetTextScale(4, 4);
    int t_width = gfx_GetStringWidth(tgt);
    gfx_PrintStringXY(tgt, (320 - t_width) / 2, 90);

    // User Input Display
    gfx_SetTextScale(2, 2);
    gfx_SetTextXY(10, 150);
    gfx_PrintString("Input:");
    
    gfx_SetTextScale(3, 3);
    gfx_SetTextFGColor(GFX_BLUE); // User text is blue
    int i_width = gfx_GetStringWidth(inp);
    gfx_PrintStringXY(inp, (320 - i_width) / 2, 175);
}

int main(void) {
    bool running = true;
    int score = 0;
    int total_time = 0;
    int rounds = 0;
    int avg_ms = 0;

    // Previous key state for edge detection
    kb_key_t prev_key_group_3 = 0;
    kb_key_t prev_key_group_4 = 0;
    kb_key_t prev_key_group_5 = 0;
    kb_key_t prev_key_group_6 = 0; // ops + enter + clear
    kb_key_t prev_key_group_1 = 0; // del

    uint32_t start_time;

    srand(rtc_Time());
    gfx_Begin();
    gfx_SetDrawBuffer();

    generate_target();
    input_str[0] = '\0';
    start_time = clock();

    while (running) {
        kb_Scan();

        // Check our defined numeric/symbol keys
        for (int i = 0; i < NUM_KEYS; i++) {
            uint8_t grp = keys[i].group;
            uint8_t bit = keys[i].bit;
            
            // Determine if key is down now
            bool is_down = kb_Data[grp] & bit;
            
            // Determine if key was down last frame (manual check)
            bool was_down = false;
            if (grp == 3) was_down = prev_key_group_3 & bit;
            else if (grp == 4) was_down = prev_key_group_4 & bit;
            else if (grp == 5) was_down = prev_key_group_5 & bit;
            else if (grp == 6) was_down = prev_key_group_6 & bit;

            // If Down NOW but NOT before -> Key Press Event
            if (is_down && !was_down) {
                // Prevent buffer overflow
                if (strlen(input_str) < 12) {
                    int len = strlen(input_str);
                    input_str[len] = keys[i].character;
                    input_str[len + 1] = '\0';
                }
            }
        }

        // Handle Special Keys (Enter, Clear, Del)
        
        // ENTER (Group 6, bit 0)
        if ((kb_Data[6] & kb_Enter) && !(prev_key_group_6 & kb_Enter)) {
            // Check match
            if (strcmp(input_str, target_str) == 0) {
                // Correct
                uint32_t end = clock();
                int duration = (end - start_time) * 1000 / 32768;
                total_time += duration;
                rounds++;
                score++;
                avg_ms = total_time / rounds;

                // Flash Green
                draw_ui(score, avg_ms, target_str, input_str, true);
                gfx_BlitBuffer();
                delay(100); // Brief pause to show success

                // Reset
                generate_target();
                input_str[0] = '\0';
                start_time = clock();
            } else {
                // Wrong - clear input to retry
                input_str[0] = '\0';
                gfx_FillScreen(GFX_RED);
                gfx_FillScreen(GFX_WHITE);
            }
        }

        // Clear or Mode exits the game
        if ((kb_Data[6] & kb_Clear) || (kb_Data[1] & kb_Mode)) {
            running = false;
        }

        // DEL (Group 1, bit 2) - Backspace
        if ((kb_Data[1] & kb_Del) && !(prev_key_group_1 & kb_Del)) {
            int len = strlen(input_str);
            if (len > 0) {
                input_str[len - 1] = '\0';
            }
        }

        // Update History buffers for next frame
        prev_key_group_1 = kb_Data[1];
        prev_key_group_3 = kb_Data[3];
        prev_key_group_4 = kb_Data[4];
        prev_key_group_5 = kb_Data[5];
        prev_key_group_6 = kb_Data[6];

        // Redraw
        draw_ui(score, avg_ms, target_str, input_str, false);
        gfx_BlitBuffer();
    }

    gfx_End();
    os_ClrHome();
    os_PutStrFull("Training Complete.");
    while (!os_GetCSC());
    return 0;
}