#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <stdlib.h>

PSP_MODULE_INFO("Night City Ripperdoc", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

unsigned int *vram = (unsigned int*)0x44000000;

// --- БАЗОВЫЕ ФУНКЦИИ РЕНДЕРА ---

void drawRect(int x, int y, int w, int h, unsigned int color) {
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            int sx = x + i, sy = y + j;
            if (sx >= 0 && sx < SCREEN_WIDTH && sy >= 0 && sy < SCREEN_HEIGHT) {
                vram[sy * BUF_WIDTH + sx] = color;
            }
        }
    }
}

// Пиксельный шрифт 5x7
void drawChar(char c, int x, int y, unsigned int color) {
    unsigned char pattern[7] = {0};
    switch(c) {
        case 'А': { unsigned char p[] = {0x1E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Б': { unsigned char p[] = {0x1F, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x1E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'В': { unsigned char p[] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'З': { unsigned char p[] = {0x0E, 0x11, 0x01, 0x06, 0x01, 0x11, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'И': { unsigned char p[] = {0x11, 0x13, 0x15, 0x19, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'М': { unsigned char p[] = {0x11, 0x1B, 0x15, 0x11, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Н': { unsigned char p[] = {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'О': { unsigned char p[] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'П': { unsigned char p[] = {0x1F, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Р': { unsigned char p[] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'С': { unsigned char p[] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Т': { unsigned char p[] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'У': { unsigned char p[] = {0x11, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Ш': { unsigned char p[] = {0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x1F}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Д': { unsigned char p[] = {0x06, 0x0A, 0x0A, 0x0A, 0x1F, 0x11, 0x00}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Е': { unsigned char p[] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Й': { unsigned char p[] = {0x1F, 0x11, 0x13, 0x15, 0x19, 0x11, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Ь': { unsigned char p[] = {0x10, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x1E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Я': { unsigned char p[] = {0x0F, 0x11, 0x11, 0x0F, 0x05, 0x09, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Л': { unsigned char p[] = {0x07, 0x09, 0x09, 0x09, 0x09, 0x09, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'К': { unsigned char p[] = {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Ж': { unsigned char p[] = {0x15, 0x15, 0x15, 0x0E, 0x15, 0x15, 0x15}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case ' ': break;
        default: break;
    }

    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 5; col++) {
            if (pattern[row] & (1 << (4 - col))) {
                drawRect(x + col * 2, y + row * 2, 2, 2, color); // Масштаб х2 для пиксельности
            }
        }
    }
}

void drawText(const char* text, int x, int y, unsigned int color) {
    int cx = x;
    while (*text) {
        if (*text != ' ') drawChar(*text, cx, y, color);
        cx += 12; // Ширина буквы + пробел
        text++;
    }
}

// --- ГЛАВНЫЙ КОД ---

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    
    srand(0x12345678); // Инициализация рандома

    int state = 0; 
    int hasPart = 0; 
    int partInstalled = 0; 
    
    // Курсор
    int cursorX = SCREEN_WIDTH / 2;
    int cursorY = SCREEN_HEIGHT / 2;
    
    // Мини-игра
    int combo[4] = {0, 1, 2, 3};
    int miniGameIndex = 0;
    int failTimer = 0;
    int showFail = 0;
    
    int prevButtons = 0;

    // Генерация новой последовательности
    void generateCombo() {
        for(int i=0; i<4; i++) combo[i] = rand() % 4;
        miniGameIndex = 0;
        failTimer = 0;
        showFail = 0;
    }

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        
        // Движение курсора (Стик и Крестовина)
        if (pad.Lx < 100 || (pad.Buttons & PSP_CTRL_LEFT)) cursorX -= 4;
        if (pad.Lx > 150 || (pad.Buttons & PSP_CTRL_RIGHT)) cursorX += 4;
        if (pad.Ly < 100 || (pad.Buttons & PSP_CTRL_UP)) cursorY -= 4;
        if (pad.Ly > 150 || (pad.Buttons & PSP_CTRL_DOWN)) cursorY += 4;
        
        // Ограничение курсора
        if (cursorX < 10) cursorX = 10;
        if (cursorX > SCREEN_WIDTH - 10) cursorX = SCREEN_WIDTH - 10;
        if (cursorY < 10) cursorY = 10;
        if (cursorY > SCREEN_HEIGHT - 10) cursorY = SCREEN_HEIGHT - 10;

        if (state == 0) {
            // Взять деталь (навести на левый квадрат)
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 80 && cursorX < 140 && cursorY > 100 && cursorY < 160) {
                    hasPart = 1; state = 1;
                }
            }
        } else if (state == 1) {
            // Установить деталь (навести на правый квадрат)
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 320 && cursorX < 380 && cursorY > 100 && cursorY < 160) {
                    partInstalled = 1; state = 2;
                }
            }
        } else if (state == 2) {
            // Прошить (навести на центр и нажать треугольник)
            if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) {
                if (cursorX > SCREEN_WIDTH/2 - 30 && cursorX < SCREEN_WIDTH/2 + 30 && 
                    cursorY > SCREEN_HEIGHT/2 - 30 && cursorY < SCREEN_HEIGHT/2 + 30) {
                    state = 3; generateCombo();
                }
            }
        } else if (state == 3) {
            if (showFail > 0) {
                showFail--;
                if (showFail == 0) generateCombo();
            } else {
                int pressed = -1;
                if ((pad.Buttons & PSP_CTRL_CROSS) && !(prevButtons & PSP_CTRL_CROSS)) pressed = 0;
                if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) pressed = 1;
                if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) pressed = 2;
                if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) pressed = 3;
                
                if (pressed != -1) {
                    if (pressed == combo[miniGameIndex]) {
                        miniGameIndex++;
                        if (miniGameIndex >= 4) { state = 0; hasPart = 0; partInstalled = 0; } // Успех
                    } else {
                        showFail = 60; // Показать ошибку на секунду
                    }
                }
            }
        }

        prevButtons = pad.Buttons;

        // --- РЕНДЕР ---
        // Пиксельный фон (сетка)
        drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF111111);
        for(int i=0; i<SCREEN_WIDTH; i+=16) drawRect(i, 0, 1, SCREEN_HEIGHT, 0xFF222222);
        for(int j=0; j<SCREEN_HEIGHT; j+=16) drawRect(0, j, SCREEN_WIDTH, 1, 0xFF222222);

        // Верхняя панель
        drawRect(0, 0, SCREEN_WIDTH, 30, 0xFF0A0A0A);
        drawRect(0, 30, SCREEN_WIDTH, 2, 0xFF00FFFF);
        drawText("ДЕНЬ 1", 10, 8, 0xFF00FFFF);
        drawText("НЕ НАЛОЖАЙ", SCREEN_WIDTH - 110, 8, 0xFFFF0000); // Красный текст

        if (state == 0) {
            drawText("ВОЗЬМИ ДЕТАЛЬ", 80, 60, 0xFFFFFFFF);
            drawRect(80, 100, 60, 60, 0xFF333333); // Слот 1
            drawRect(80, 100, 60, 2, 0xFFFFFF00);
            drawRect(80, 158, 60, 2, 0xFFFFFF00);
            drawRect(80, 100, 2, 60, 0xFFFFFF00);
            drawRect(138, 100, 2, 60, 0xFFFFFF00);
        } 
        else if (state == 1) {
            drawText("УСТАНОВИ ДЕТАЛЬ", 280, 60, 0xFFFFFFFF);
            if (hasPart) drawRect(80, 100, 60, 60, 0xFF00FF00); // Деталь в руках
            drawRect(320, 100, 60, 60, 0xFF333333); // Слот 2
            drawRect(320, 100, 60, 2, 0xFFFFFF00);
            drawRect(320, 158, 60, 2, 0xFFFFFF00);
            drawRect(320, 100, 2, 60, 0xFFFFFF00);
            drawRect(378, 100, 2, 60, 0xFFFFFF00);
        }
        else if (state == 2) {
            drawText("ПРОШИТЬ ИМПЛАНТ", SCREEN_WIDTH/2 - 90, 80, 0xFFFFFFFF);
            drawRect(SCREEN_WIDTH/2 - 30, SCREEN_HEIGHT/2 - 30, 60, 60, 0xFF003300);
            drawRect(SCREEN_WIDTH/2 - 30, SCREEN_HEIGHT/2 - 30, 60, 2, 0xFF00FF00);
            drawRect(SCREEN_WIDTH/2 - 30, SCREEN_HEIGHT/2 + 28, 60, 2, 0xFF00FF00);
            drawRect(SCREEN_WIDTH/2 - 30, SCREEN_HEIGHT/2 - 30, 2, 60, 0xFF00FF00);
            drawRect(SCREEN_WIDTH/2 + 28, SCREEN_HEIGHT/2 - 30, 2, 60, 0xFF00FF00);
        }
        else if (state == 3) {
            drawText("ПРОШИВКА", SCREEN_WIDTH/2 - 40, 60, 0xFFFFFF00);
            
            if (showFail > 0) {
                drawText("ОШИБКА", SCREEN_WIDTH/2 - 30, 120, 0xFFFF0000);
            } else {
                // Рисуем последовательность кнопок (символы)
                for (int i = 0; i < 4; i++) {
                    int cx = 160 + i * 40;
                    int cy = 100;
                    if (i < miniGameIndex) {
                        drawRect(cx, cy, 24, 24, 0xFF555555); // Пройдено
                    } else if (i == miniGameIndex) {
                        drawRect(cx, cy, 24, 24, 0xFF00FFFF); // Текущее
                    } else {
                        // Показываем будущие кнопки (иконки)
                        drawRect(cx, cy, 24, 24, 0xFF333333);
                        if (combo[i] == 0) drawText("X", cx + 6, cy + 4, 0xFFFFFFFF); // Крест
                        if (combo[i] == 1) drawText("O", cx + 6, cy + 4, 0xFFFFFFFF); // Круг
                        if (combo[i] == 2) drawText("[]", cx + 4, cy + 4, 0xFFFFFFFF); // Квадрат
                        if (combo[i] == 3) drawText("^", cx + 6, cy + 4, 0xFFFFFFFF); // Треугольник
                    }
                }
            }
        }

        // Рисуем Курсор (Точка)
        drawRect(cursorX - 2, cursorY - 2, 5, 5, 0xFFFF00FF); // Маджента
        drawRect(cursorX - 1, cursorY - 1, 3, 3, 0xFFFFFFFF); // Белый центр

        sceDisplayWaitVblankStart();
    }
    return 0;
}
