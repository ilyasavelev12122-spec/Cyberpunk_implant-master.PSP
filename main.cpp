#include <pspkernel.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("Direct Draw", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

// Адрес видеопамяти PSP
unsigned int *vram = (unsigned int*)0x44000000;

// Функция ручной заливки прямоугольника
void drawRectManual(int x, int y, int w, int h, unsigned int color) {
    // Ограничиваем, чтобы не вылезти за экран
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCREEN_WIDTH) w = SCREEN_WIDTH - x;
    if (y + h > SCREEN_HEIGHT) h = SCREEN_HEIGHT - y;

    for (int j = y; j < y + h; j++) {
        for (int i = x; i < x + w; i++) {
            // Формула для видеопамяти PSP (ширина строки 512, а не 480)
            vram[j * BUF_WIDTH + i] = color;
        }
    }
}

int main() {
    // Настраиваем экран
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceDisplayWaitVblankStart();

    while (1) {
        // 1. Заливаем весь экран серым (стол)
        drawRectManual(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF555555);

        // 2. Рисуем синий презент по центру
        drawRectManual(SCREEN_WIDTH/2 - 60, SCREEN_HEIGHT/2 - 60, 120, 120, 0xFF0000FF);

        // Ждем кадр
        sceDisplayWaitVblankStart();
    }
    return 0;
}
