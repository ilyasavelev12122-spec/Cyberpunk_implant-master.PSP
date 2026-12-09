#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <stdlib.h>
#include "textures.h" // Наши картинки

PSP_MODULE_INFO("Night City Ripperdoc", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

unsigned int *vram = (unsigned int*)0x44000000;

// Рисуем картинку
void drawImage(int x, int y, int w, int h, unsigned int *data, int texW, int texH) {
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            int sx = x + i, sy = y + j;
            if (sx >= 0 && sx < SCREEN_WIDTH && sy >= 0 && sy < SCREEN_HEIGHT) {
                int texX = (i * texW) / w;
                int texY = (j * texH) / h;
                unsigned int color = data[texY * texW + texX];
                if (color != 0x00000000) {
                    vram[sy * BUF_WIDTH + sx] = color;
                }
            }
        }
    }
}

// Текст (шрифт 5x7)
void drawChar(char c, int x, int y, unsigned int color) {
    unsigned char pattern[7] = {0};
    switch(c) {
        case 'А': { unsigned char p[] = {0x1E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Б': { unsigned char p[] = {0x1F, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x1E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'В': { unsigned char p[] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Д': { unsigned char p[] = {0x06, 0x0A, 0x0A, 0x0A, 0x1F, 0x11, 0x00}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Е': { unsigned char p[] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'З': { unsigned char p[] = {0x0E, 0x11, 0x01, 0x06, 0x01, 0x11, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'И': { unsigned char p[] = {0x11, 0x13, 0x15, 0x19, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Й': { unsigned char p[] = {0x1F, 0x11, 0x13, 0x15, 0x19, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'К': { unsigned char p[] = {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Л': { unsigned char p[] = {0x07, 0x09, 0x09, 0x09, 0x09, 0x09, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'М': { unsigned char p[] = {0x11, 0x1B, 0x15, 0x11, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Н': { unsigned char p[] = {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'О': { unsigned char p[] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'П': { unsigned char p[] = {0x1F, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Р': { unsigned char p[] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'С': { unsigned char p[] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Т': { unsigned char p[] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'У': { unsigned char p[] = {0x11, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Ш': { unsigned char p[] = {0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x1F}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Ь': { unsigned char p[] = {0x10, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x1E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case ' ': break;
        default: break;
    }
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 5; col++) {
            if (pattern[row] & (1 << (4 - col))) {
                for(int sx=0; sx<2; sx++) for(int sy=0; sy<2; sy++) {
                    int px = x + col*2 + sx, py = y + row*2 + sy;
                    if(px>=0 && px<SCREEN_WIDTH && py>=0 && py<SCREEN_HEIGHT) vram[py * BUF_WIDTH + px] = color;
                }
            }
        }
    }
}

void drawTextOutlined(const char* text, int x, int y, unsigned int color) {
    int cx = x;
    while (*text) {
        if (*text != ' ') {
            drawChar(*text, cx + 2, y + 2, 0xFF000000);
            drawChar(*text, cx, y, color);
        }
        cx += 12; text++;
    }
}

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;

    int cursorX = SCREEN_WIDTH / 2;
    int cursorY = SCREEN_HEIGHT / 2;

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);

        if (pad.Lx < 100 || (pad.Buttons & PSP_CTRL_LEFT)) cursorX -= 3;
        if (pad.Lx > 150 || (pad.Buttons & PSP_CTRL_RIGHT)) cursorX += 3;
        if (pad.Ly < 100 || (pad.Buttons & PSP_CTRL_UP)) cursorY -= 3;
        if (pad.Ly > 150 || (pad.Buttons & PSP_CTRL_DOWN)) cursorY += 3;
        if (cursorX < 10) cursorX = 10; 
        if (cursorX > SCREEN_WIDTH - 10) cursorX = SCREEN_WIDTH - 10;
        if (cursorY < 10) cursorY = 10; 
        if (cursorY > SCREEN_HEIGHT - 10) cursorY = SCREEN_HEIGHT - 10;

        // --- РЕНДЕР ---
        // 1. Фон
        #ifdef BACKGROUND_W
        drawImage(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, background_data, BACKGROUND_W, BACKGROUND_H);
        #else
        for(int i=0; i<SCREEN_WIDTH*SCREEN_HEIGHT; i++) vram[i] = 0xFF1A1A1A;
        #endif

        // 2. Стол внизу
        #ifdef METAL_TABLE_W
        drawImage(0, 150, SCREEN_WIDTH, 122, metal_table_data, METAL_TABLE_W, METAL_TABLE_H);
        #else
        for(int y=150; y<SCREEN_HEIGHT; y++) for(int x=0; x<SCREEN_WIDTH; x++) vram[y*BUF_WIDTH+x] = 0xFF2A2A2A;
        #endif

        // 3. Чип
        #ifdef CHIP_W
        drawImage(SCREEN_WIDTH/2 - 32, 170, 64, 64, chip_data, CHIP_W, CHIP_H);
        #else
        for(int y=170; y<234; y++) for(int x=SCREEN_WIDTH/2-32; x<SCREEN_WIDTH/2+32; x++) vram[y*BUF_WIDTH+x] = 0xFF0000FF;
        #endif

        // Текст
        drawTextOutlined("НАЖМИ X ЧТОБЫ ВЗЯТЬ", 140, 240, 0xFFFF0000);
        
        // Курсор
        for(int i=-2; i<=2; i++) for(int j=-2; j<=2; j++) {
            int px = cursorX + i, py = cursorY + j;
            if(px>=0 && px<SCREEN_WIDTH && py>=0 && py<SCREEN_HEIGHT) vram[py * BUF_WIDTH + px] = 0xFFFF00FF;
        }

        sceDisplayWaitVblankStart();
    }
    return 0;
}
