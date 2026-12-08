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

// --- БАЗОВЫЕ ФУНКЦИИ ---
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

// Шрифт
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

// --- УЛУЧШЕННЫЕ МОДЕЛЬКИ ---
void drawPart(int type, int x, int y, int isBroken) {
    unsigned int baseC = 0xFF004400; // Темно-зеленая плата
    unsigned int chipC = 0xFF00FF00; // Ярко-зеленый чип
    unsigned int goldC = 0xFFFFFF00; // Золотые контакты
    
    if (isBroken) {
        baseC = 0xFF220000; // Темно-красная (горелая) плата
        chipC = 0xFFFF0000; // Красный (сгоревший) чип
        goldC = 0xFF000000; // Черные контакты
    }

    // Базовая плата
    drawRect(x + 2, y + 2, 26, 26, baseC);
    
    // Уникальные узоры для разных деталей
    if (type == 0) { // Процессор
        drawRect(x + 8, y + 8, 14, 14, chipC);
        drawRect(x + 10, y + 10, 10, 10, goldC);
    } else if (type == 1) { // Конденсатор
        drawRect(x + 6, y + 10, 18, 10, chipC);
        drawRect(x + 8, y + 12, 4, 6, goldC);
        drawRect(x + 18, y + 12, 4, 6, goldC);
    } else if (type == 2) { // Антенна
        drawRect(x + 12, y + 4, 6, 16, chipC);
        drawRect(x + 13, y - 2, 4, 8, goldC);
    } else if (type == 3) { // Чип памяти
        drawRect(x + 4, y + 4, 22, 22, chipC);
        for(int i=0; i<3; i++) drawRect(x + 6, y + 6 + i*6, 18, 2, goldC);
    } else if (type == 4) { // Разъем
        drawRect(x + 4, y + 12, 8, 6, goldC);
        drawRect(x + 18, y + 12, 8, 6, goldC);
        drawRect(x + 8, y + 6, 14, 4, chipC);
    } else if (type == 5) { // Катушка
        for(int i=0; i<4; i++) drawRect(x + 8, y + 6 + i*5, 14, 3, chipC);
    } else if (type == 6) { // Сенсор
        drawRect(x + 10, y + 10, 10, 10, chipC);
        drawRect(x + 14, y + 14, 2, 2, 0xFFFFFFFF);
    } else if (type == 7) { // Батарея
        drawRect(x + 4, y + 6, 22, 16, chipC);
        drawRect(x + 6, y + 8, 6, 12, goldC);
    } else if (type == 8) { // Оптика
        drawRect(x + 8, y + 8, 14, 14, chipC);
        drawRect(x + 10, y + 10, 10, 10, 0xFF00AAAA);
    }

    // Трещины и выгоревшие пятна для сломанных
    if (isBroken) {
        for(int i=0; i<6; i++) drawRect(x + 6 + i*3, y + 6 + i*3, 2, 2, 0xFFFFFFFF); // Трещина
        drawRect(x + 18, y + 18, 6, 6, 0xFF000000); // Черное пятно
    }
}

void generateCombo(int *combo) { for(int i=0; i<4; i++) combo[i] = rand() % 4; }

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    srand(0x12345678);

    int state = 0; 
    int dialogueID = rand() % 5;
    int safeStart = 0; // Защита от случайного нажатия при запуске
    
    int parts[9] = {0,1,2,3,4,5,6,7,8};
    int broken[9] = {0};
    int empty[9] = {0};
    
    int cursorX = SCREEN_WIDTH / 2;
    int cursorY = SCREEN_HEIGHT / 2;
    int hasPartInHand = -1;
    int partsToFix = 0;
    int fixedCount = 0;
    
    int combo[4] = {0, 1, 2, 3};
    int miniGameIndex = 0;
    int showFail = 0;
    int prevButtons = 0;

    const char* clientLines[] = {
        "МОЙ ЧИП ГОРИТ, ПОМОГИ!",
        "НАЙДИ ПОЛОМКУ, Я ХОРОШО ЗАПЛАЧУ",
        "ТОЛЬКО АККУРАТНО, ЭТО ДОРОГОЙ ИМПЛАНТ",
        "ЧТО-ТО ЩЕЛКАЕТ В ГОЛОВЕ...",
        "ПРОСТО ПОЧИНИ, БЕЗ ВОПРОСОВ"
    };

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        
        // Пропускаем первые 10 кадров, чтобы кнопки "отлипли"
        if (safeStart < 10) { safeStart++; prevButtons = pad.Buttons; continue; }
        
        if (pad.Lx < 100 || (pad.Buttons & PSP_CTRL_LEFT)) cursorX -= 5;
        if (pad.Lx > 150 || (pad.Buttons & PSP_CTRL_RIGHT)) cursorX += 5;
        if (pad.Ly < 100 || (pad.Buttons & PSP_CTRL_UP)) cursorY -= 5;
        if (pad.Ly > 150 || (pad.Buttons & PSP_CTRL_DOWN)) cursorY += 5;
        if (cursorX < 10) cursorX = 10; if (cursorX > SCREEN_WIDTH - 10) cursorX = SCREEN_WIDTH - 10;
        if (cursorY < 10) cursorY = 10; if (cursorY > SCREEN_HEIGHT - 10) cursorY = SCREEN_HEIGHT - 10;

        // Логика
        if (state == 0) { // Экран приема
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                state = 1;
                partsToFix = 3 + rand() % 3;
                for(int i=0; i<9; i++) { broken[i] = 0; empty[i] = 0; }
                for(int i=0; i<partsToFix; i++) {
                    int idx = rand() % 9;
                    broken[idx] = 1;
                }
            }
        } else if (state == 1) { // Ремонт
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                // Имплант
                if (cursorX > 40 && cursorX < 210 && cursorY > 60 && cursorY < 210) {
                    int gx = (cursorX - 40) / 55;
                    int gy = (cursorY - 60) / 50;
                    if (gx >= 0 && gx < 3 && gy >= 0 && gy < 3) {
                        int idx = gy * 3 + gx;
                        if (broken[idx] && hasPartInHand == -1) {
                            broken[idx] = 0; empty[idx] = 1;
                        } else if (empty[idx] && hasPartInHand != -1) {
                            empty[idx] = 0; hasPartInHand = -1;
                            fixedCount++;
                        }
                    }
                } 
                // Коробка
                else if (cursorX > 300 && cursorX < 380 && cursorY > 150 && cursorY < 230) {
                    if (hasPartInHand == -1) hasPartInHand = rand() % 9;
                }
            }
            
            if (fixedCount >= partsToFix) {
                state = 2; generateCombo(combo); miniGameIndex = 0;
            }
        } else if (state == 2) { // Прошивка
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
                        if (miniGameIndex >= 4) { state = 3; } 
                    } else { showFail = 60; }
                }
            }
        } else if (state == 3) { // Финал
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                state = 0; hasPartInHand = -1; fixedCount = 0;
                dialogueID = rand() % 5;
            }
        }

        prevButtons = pad.Buttons;

        // --- РЕНДЕР ---
        drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF111111);
        
        drawRect(0, 0, SCREEN_WIDTH, 30, 0xFF0A0A0A);
        drawRect(0, 30, SCREEN_WIDTH, 2, 0xFF00FFFF);
        drawText("РИПЕРДОК", 10, 8, 0xFF00FFFF);
        
        if (state == 0) { // Рука и Диалог
            drawRect(20, 40, 440, 40, 0xFF000000);
            drawRect(20, 40, 440, 2, 0xFF00FFFF);
            drawRect(20, 78, 440, 2, 0xFF00FFFF);
            drawText("КЛИЕНТ:", 30, 48, 0xFFFFFF00);
            drawText(clientLines[dialogueID], 90, 48, 0xFFFFFFFF);
            
            // Рука
            drawRect(50, 100, 60, 100, 0xFF444444); 
            drawRect(90, 120, 40, 60, 0xFF555555); // Ладонь
            drawRect(120, 110, 10, 20, 0xFF555555); // Палец 1
            drawRect(120, 140, 10, 20, 0xFF555555); // Палец 2
            drawPart(0, 110, 130, 1); // Чип
            
            drawText("НАЖМИ КВАДРАТ ЧТОБЫ ВЗЯТЬ", 150, 220, 0xFFAAAAAA);
        }
        else if (state == 1) { // Ремонт
            drawText("ЗАМЕНИ СЛОМАННЫЕ ДЕТАЛИ", 120, 40, 0xFFFFFFFF);
            drawRect(40, 60, 170, 150, 0xFF222222); // Чип
            for(int y=0; y<3; y++) {
                for(int x=0; x<3; x++) {
                    int idx = y*3 + x;
                    int px = 50 + x*55;
                    int py = 60 + y*50;
                    if (empty[idx]) { drawRect(px, py, 30, 30, 0xFF000000); drawRect(px, py, 30, 2, 0xFF555555); }
                    else { drawPart(parts[idx], px, py, broken[idx]); }
                }
            }
            drawRect(300, 150, 80, 80, 0xFFAAAA00);
            drawText("ДЕТАЛИ", 310, 180, 0xFF000000);
            if (hasPartInHand != -1) drawPart(hasPartInHand, 325, 200, 0);
        }
        else if (state == 2) { // Прошивка
            drawText("ПРОШИВКА", SCREEN_WIDTH/2 - 40, 60, 0xFFFFFF00);
            if (showFail > 0) { drawText("ОШИБКА", SCREEN_WIDTH/2 - 30, 120, 0xFFFF0000); }
            else {
                for (int i = 0; i < 4; i++) {
                    int cx = 160 + i * 40, cy = 100;
                    if (i < miniGameIndex) drawRect(cx, cy, 24, 24, 0xFF555555);
                    else if (i == miniGameIndex) drawRect(cx, cy, 24, 24, 0xFF00FFFF);
                    else drawRect(cx, cy, 24, 24, 0xFF333333);
                    
                    int type = combo[i];
                    if (type == 0) { for (int j = 0; j < 12; j++) { drawRect(cx+6+j, cy+6+j, 1, 1, 0xFFFFFFFF); drawRect(cx+17-j, cy+6+j, 1, 1, 0xFFFFFFFF); } }
                    if (type == 1) { for (int j = 0; j < 12; j++) for (int k = 0; k < 12; k++) { int dx = j - 6, dy = k - 6; if (dx*dx + dy*dy > 20 && dx*dx + dy*dy < 35) drawRect(cx+6+j, cy+6+k, 1, 1, 0xFFFFFFFF); } }
                    if (type == 2) { drawRect(cx+6, cy+6, 12, 2, 0xFFFFFFFF); drawRect(cx+6, cy+16, 12, 2, 0xFFFFFFFF); drawRect(cx+6, cy+6, 2, 12, 0xFFFFFFFF); drawRect(cx+16, cy+6, 2, 12, 0xFFFFFFFF); }
                    if (type == 3) { for (int j = 0; j < 6; j++) { drawRect(cx+6+j, cy+16-j*2, 2, 2, 0xFFFFFFFF); drawRect(cx+17-j, cy+16-j*2, 2, 2, 0xFFFFFFFF); } drawRect(cx+8, cy+16, 8, 2, 0xFFFFFFFF); }
                }
            }
        }
        else if (state == 3) { // Финал
            drawText("ИМПЛАНТ ГОТОВ!", 160, 60, 0xFF00FF00);
            drawPart(0, 210, 100, 0); drawPart(4, 240, 100, 0);
            drawText("КЛИЕНТ ДОВОЛЕН", 160, 180, 0xFFFFFFFF);
            drawText("НАЖМИ КВАДРАТ", 160, 220, 0xFFAAAAAA);
        }

        if (state == 1) {
            drawRect(cursorX - 2, cursorY - 2, 5, 5, 0xFFFF00FF);
            drawRect(cursorX - 1, cursorY - 1, 3, 3, 0xFFFFFFFF);
        }

        sceDisplayWaitVblankStart();
    }
    return 0;
}
