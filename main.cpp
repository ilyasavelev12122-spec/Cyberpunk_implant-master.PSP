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

// Рисуем символы кнопок (Крест, Круг, Квадрат, Треугольник)
void drawButtonIcon(int type, int x, int y, unsigned int color) {
    if (type == 0) { // Крест (X)
        for (int i = 0; i < 12; i++) { drawRect(x + i, y + i, 2, 2, color); drawRect(x + 11 - i, y + i, 2, 2, color); }
    } else if (type == 1) { // Круг (O)
        for (int i = 0; i < 12; i++) {
            for (int j = 0; j < 12; j++) {
                int dx = i - 6, dy = j - 6;
                if (dx*dx + dy*dy > 20 && dx*dx + dy*dy < 35) drawRect(x + i, y + j, 1, 1, color);
            }
        }
    } else if (type == 2) { // Квадрат ([])
        drawRect(x, y, 12, 2, color); drawRect(x, y+10, 12, 2, color);
        drawRect(x, y, 2, 12, color); drawRect(x+10, y, 2, 12, color);
    } else if (type == 3) { // Треугольник (^)
        for (int i = 0; i < 6; i++) { drawRect(x + i, y + 10 - i*2, 2, 2, color); drawRect(x + 11 - i, y + 10 - i*2, 2, 2, color); }
        drawRect(x + 2, y + 10, 8, 2, color);
    }
}

// Шрифт 5x7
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
            if (pattern[row] & (1 << (4 - col))) drawRect(x + col * 2, y + row * 2, 2, 2, color);
        }
    }
}

void drawText(const char* text, int x, int y, unsigned int color) {
    int cx = x;
    while (*text) {
        if (*text != ' ') drawChar(*text, cx, y, color);
        cx += 12; text++;
    }
}

void generateCombo(int *combo) { for(int i=0; i<4; i++) combo[i] = rand() % 4; }

// --- МОДЕЛЬКИ ---

// 1. Имплант в руке (просто чип)
void drawImplant(int x, int y) {
    drawRect(x + 10, y + 10, 20, 20, 0xFF00FF00); // Плата
    drawRect(x + 15, y + 5, 4, 10, 0xFFFFFF00);   // Контакт
    drawRect(x + 25, y + 5, 4, 10, 0xFFFFFF00);   // Контакт
}

// 2. Сломанная деталь (красная)
void drawBrokenPart(int x, int y) {
    drawRect(x + 5, y + 5, 10, 10, 0xFFFF0000);
    drawRect(x + 10, y, 4, 20, 0xFF444444); // Трещина
}

// 3. Новая деталь (синяя)
void drawNewPart(int x, int y) {
    drawRect(x + 5, y + 5, 10, 10, 0xFF00FFFF);
}

// --- ГЛАВНЫЙ ЦИКЛ ---
int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    srand(0x12345678);

    int state = 0; 
    // 0: Взять у клиента, 1: Положить на стол, 2: Разобрать (выкинуть), 
    // 3: Вставить новую, 4: Прошить, 5: Вернуть и получить бабки
    
    long long eddies = 0;
    int cursorX = SCREEN_WIDTH / 2;
    int cursorY = SCREEN_HEIGHT / 2;
    
    int combo[4] = {0, 1, 2, 3};
    int miniGameIndex = 0;
    int failTimer = 0;
    int showFail = 0;
    int prevButtons = 0;

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        
        // Движение курсора
        if (pad.Lx < 100 || (pad.Buttons & PSP_CTRL_LEFT)) cursorX -= 5;
        if (pad.Lx > 150 || (pad.Buttons & PSP_CTRL_RIGHT)) cursorX += 5;
        if (pad.Ly < 100 || (pad.Buttons & PSP_CTRL_UP)) cursorY -= 5;
        if (pad.Ly > 150 || (pad.Buttons & PSP_CTRL_DOWN)) cursorY += 5;
        
        if (cursorX < 10) cursorX = 10; if (cursorX > SCREEN_WIDTH - 10) cursorX = SCREEN_WIDTH - 10;
        if (cursorY < 10) cursorY = 10; if (cursorY > SCREEN_HEIGHT - 10) cursorY = SCREEN_HEIGHT - 10;

        // Логика взаимодействия
        if (state == 0) { // Взять у клиента
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 50 && cursorX < 120 && cursorY > 100 && cursorY < 170) state = 1;
            }
        } else if (state == 1) { // Положить на стол
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 200 && cursorX < 280 && cursorY > 100 && cursorY < 180) state = 2;
            }
        } else if (state == 2) { // Разобрать (выкинуть сломанную)
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 200 && cursorX < 280 && cursorY > 100 && cursorY < 180) state = 3;
            }
        } else if (state == 3) { // Вставить новую
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 200 && cursorX < 280 && cursorY > 100 && cursorY < 180) state = 4;
            }
        } else if (state == 4) { // Прошить
            if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) {
                if (cursorX > SCREEN_WIDTH/2 - 40 && cursorX < SCREEN_WIDTH/2 + 40 && 
                    cursorY > SCREEN_HEIGHT/2 - 40 && cursorY < SCREEN_HEIGHT/2 + 40) {
                    state = 5; generateCombo(combo); miniGameIndex = 0;
                }
            }
        } else if (state == 5) { // Мини-игра
            if (showFail > 0) {
                showFail--;
                if (showFail == 0) { generateCombo(combo); miniGameIndex = 0; }
            } else {
                int pressed = -1;
                if ((pad.Buttons & PSP_CTRL_CROSS) && !(prevButtons & PSP_CTRL_CROSS)) pressed = 0;
                if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) pressed = 1;
                if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) pressed = 2;
                if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) pressed = 3;
                
                if (pressed != -1) {
                    if (pressed == combo[miniGameIndex]) {
                        miniGameIndex++;
                        if (miniGameIndex >= 4) { 
                            state = 6; // Успех! Теперь отдаем и получаем деньги
                            eddies += 100; 
                        } 
                    } else {
                        showFail = 60; 
                    }
                }
            }
        } else if (state == 6) { // Отдать и получить деньги
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                 state = 0; // Новый клиент
            }
        }

        prevButtons = pad.Buttons;

        // --- РЕНДЕР ---
        drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF111111);
        for(int i=0; i<SCREEN_WIDTH; i+=16) drawRect(i, 0, 1, SCREEN_HEIGHT, 0xFF222222);
        for(int j=0; j<SCREEN_HEIGHT; j+=16) drawRect(0, j, SCREEN_WIDTH, 1, 0xFF222222);

        // Верхняя панель (Деньги)
        drawRect(0, 0, SCREEN_WIDTH, 30, 0xFF0A0A0A);
        drawRect(0, 30, SCREEN_WIDTH, 2, 0xFF00FFFF);
        drawText("ЕВРОДОЛЛАРЫ:", 10, 8, 0xFFFFFF00);
        // Вывод денег (упрощенно)
        int e100 = eddies / 100; drawRect(150, 8, e100 * 10 + 5, 14, 0xFFFFFF00);
        
        // Отрисовка сцены по этапам
        if (state == 0) {
            drawText("ВОЗЬМИ У КЛИЕНТА", 50, 60, 0xFFFFFFFF);
            // Рука клиента
            drawRect(50, 100, 70, 70, 0xFF555555); 
            drawImplant(60, 110);
        } 
        else if (state == 1) {
            drawText("ПОЛОЖИ НА СТОЛ", 200, 60, 0xFFFFFFFF);
            // Стол
            drawRect(200, 100, 80, 80, 0xFF333333);
            // Имплант в руке (слева)
            drawRect(50, 100, 70, 70, 0xFF555555);
            drawImplant(60, 110);
        }
        else if (state == 2) {
            drawText("ВЫКИНЬ СЛОМАННОЕ", 200, 60, 0xFFFFFFFF);
            drawRect(200, 100, 80, 80, 0xFF333333);
            drawBrokenPart(225, 125);
        }
        else if (state == 3) {
            drawText("ВСТАВЬ НОВУЮ ДЕТАЛЬ", 200, 60, 0xFFFFFFFF);
            drawRect(200, 100, 80, 80, 0xFF333333);
            drawNewPart(225, 125);
        }
        else if (state == 4) {
            drawText("ПРОШЕЙ ИМПЛАНТ", SCREEN_WIDTH/2 - 90, 80, 0xFFFFFFFF);
            // Кнопка прошивки
            drawRect(SCREEN_WIDTH/2 - 40, SCREEN_HEIGHT/2 - 40, 80, 80, 0xFF004400);
            drawRect(SCREEN_WIDTH/2 - 40, SCREEN_HEIGHT/2 - 40, 80, 2, 0xFF00FF00);
            drawRect(SCREEN_WIDTH/2 - 40, SCREEN_HEIGHT/2 + 38, 80, 2, 0xFF00FF00);
            drawRect(SCREEN_WIDTH/2 - 40, SCREEN_HEIGHT/2 - 40, 2, 80, 0xFF00FF00);
            drawRect(SCREEN_WIDTH/2 + 38, SCREEN_HEIGHT/2 - 40, 2, 80, 0xFF00FF00);
            drawText("TRI", SCREEN_WIDTH/2 - 15, SCREEN_HEIGHT/2 - 5, 0xFFFFFFFF);
        }
        else if (state == 5) {
            drawText("ПРОШИВКА", SCREEN_WIDTH/2 - 40, 60, 0xFFFFFF00);
            
            if (showFail > 0) {
                drawText("ОШИБКА", SCREEN_WIDTH/2 - 30, 120, 0xFFFF0000);
            } else {
                // Отрисовка последовательности
                for (int i = 0; i < 4; i++) {
                    int cx = 160 + i * 40;
                    int cy = 100;
                    if (i < miniGameIndex) {
                        drawRect(cx, cy, 24, 24, 0xFF555555); // Пройдено
                    } else if (i == miniGameIndex) {
                        drawRect(cx, cy, 24, 24, 0xFF00FFFF); // Активное
                    } else {
                        drawRect(cx, cy, 24, 24, 0xFF333333); // Фон
                    }
                    drawButtonIcon(combo[i], cx + 6, cy + 6, 0xFFFFFFFF); // Сама фигура (X, O, [], ^)
                }
            }
        }
        else if (state == 6) {
            drawText("ИМПЛАНТ ГОТОВ", 180, 60, 0xFF00FF00);
            drawImplant(220, 100);
            drawText("ПОЛУЧИ 100 $", 180, 180, 0xFFFFFF00);
        }

        // Курсор
        drawRect(cursorX - 2, cursorY - 2, 5, 5, 0xFFFF00FF);
        drawRect(cursorX - 1, cursorY - 1, 3, 3, 0xFFFFFFFF);

        sceDisplayWaitVblankStart();
    }
    return 0;
}
