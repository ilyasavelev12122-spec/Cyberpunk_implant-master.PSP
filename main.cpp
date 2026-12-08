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

// Текст с ЖИРНОЙ обводкой (теперь его 100% видно)
void drawTextOutlined(const char* text, int x, int y, unsigned int color) {
    int cx = x;
    while (*text) {
        if (*text != ' ') {
            // Толстая черная обводка
            drawChar(*text, cx + 2, y + 2, 0xFF000000);
            drawChar(*text, cx + 2, y, 0xFF000000);
            drawChar(*text, cx, y + 2, 0xFF000000);
            // Сам текст
            drawChar(*text, cx, y, color);
        }
        cx += 12; text++;
    }
}

void drawPart(int type, int x, int y, int isBroken) {
    unsigned int baseC = 0xFF004400; unsigned int chipC = 0xFF00FF00; unsigned int goldC = 0xFFFFFF00;
    if (isBroken) { baseC = 0xFF220000; chipC = 0xFFFF0000; goldC = 0xFF000000; }
    drawRect(x + 2, y + 2, 26, 26, 0xFF000000);
    drawRect(x, y, 26, 26, baseC);
    if (type == 0) { drawRect(x + 6, y + 6, 14, 14, chipC); drawRect(x + 8, y + 8, 10, 10, goldC); }
    else if (type == 1) { drawRect(x + 4, y + 8, 18, 10, chipC); drawRect(x + 6, y + 10, 4, 6, goldC); drawRect(x + 16, y + 10, 4, 6, goldC); }
    else if (type == 2) { drawRect(x + 10, y + 2, 6, 16, chipC); drawRect(x + 11, y - 4, 4, 8, goldC); }
    else if (type == 3) { drawRect(x + 2, y + 2, 22, 22, chipC); for(int i=0; i<3; i++) drawRect(x + 4, y + 4 + i*6, 18, 2, goldC); }
    else if (type == 4) { drawRect(x + 2, y + 10, 8, 6, goldC); drawRect(x + 16, y + 10, 8, 6, goldC); drawRect(x + 6, y + 4, 14, 4, chipC); }
    else if (type == 5) { for(int i=0; i<4; i++) drawRect(x + 6, y + 4 + i*5, 14, 3, chipC); }
    else if (type == 6) { drawRect(x + 8, y + 8, 10, 10, chipC); drawRect(x + 12, y + 12, 2, 2, 0xFFFFFFFF); }
    else if (type == 7) { drawRect(x + 2, y + 4, 22, 16, chipC); drawRect(x + 4, y + 6, 6, 12, goldC); }
    else if (type == 8) { drawRect(x + 6, y + 6, 14, 14, chipC); drawRect(x + 8, y + 8, 10, 10, 0xFF00AAAA); }
    if (isBroken) { for(int i=0; i<6; i++) drawRect(x + 4 + i*3, y + 4 + i*3, 2, 2, 0xFFFFFFFF); drawRect(x + 16, y + 16, 6, 6, 0xFF000000); }
}

void drawAntenna(int x, int y, int isBroken) {
    unsigned int c = isBroken ? 0xFFFF0000 : 0xFF00FFFF;
    drawRect(x + 11, y - 10, 4, 10, c);
    drawRect(x + 10, y - 12, 6, 2, isBroken ? 0xFF000000 : 0xFFFFFFFF);
}

void generateCombo(int *combo, int length) { for(int i=0; i<length; i++) combo[i] = rand() % 4; }

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    srand(0x12345678);

    int state = 0; 
    int cursorX = SCREEN_WIDTH / 2;
    int cursorY = SCREEN_HEIGHT / 2;
    
    int numParts = 9;
    int parts[9] = {0,1,2,3,4,5,6,7,8};
    int broken[9] = {0};
    int empty[9] = {0};
    int selectedPart = 0;
    int partsToFix = 0;
    int fixedCount = 0;
    int holdingImplant = 0;
    
    int antennaBroken = 0;
    int antennaEmpty = 0;

    int combo[6] = {0}; 
    int comboLength = 4;
    int miniGameIndex = 0;
    int showFail = 0;
    int prevButtons = 0;
    int diagTimer = 0;

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);

        if (pad.Lx < 100 || (pad.Buttons & PSP_CTRL_LEFT)) cursorX -= 5;
        if (pad.Lx > 150 || (pad.Buttons & PSP_CTRL_RIGHT)) cursorX += 5;
        if (pad.Ly < 100 || (pad.Buttons & PSP_CTRL_UP)) cursorY -= 5;
        if (pad.Ly > 150 || (pad.Buttons & PSP_CTRL_DOWN)) cursorY += 5;
        if (cursorX < 10) cursorX = 10; if (cursorX > SCREEN_WIDTH - 10) cursorX = SCREEN_WIDTH - 10;
        if (cursorY < 10) cursorY = 10; if (cursorY > SCREEN_HEIGHT - 10) cursorY = SCREEN_HEIGHT - 10;

        if (state == 0) { 
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 50 && cursorX < 150 && cursorY > 100 && cursorY < 180) holdingImplant = 1;
            }
            if (holdingImplant && cursorX > 250) { holdingImplant = 0; state = 1; }
        } 
        else if (state == 1) { 
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                state = 4; comboLength = 6; generateCombo(combo, comboLength); miniGameIndex = 0;
            }
        } 
        else if (state == 2) { 
            diagTimer += 2;
            if (diagTimer >= 100) { 
                state = 3; diagTimer = 0; 
                fixedCount = 0;
                partsToFix = 2 + rand() % 4; 
                for(int i=0; i<9; i++) { broken[i] = 0; empty[i] = 0; }
                for(int i=0; i<partsToFix; i++) { broken[rand() % 9] = 1; }
                antennaBroken = (rand() % 2);
                if (antennaBroken) partsToFix++;
            }
        }
        else if (state == 3) { 
            if ((pad.Buttons & PSP_CTRL_LEFT) && !(prevButtons & PSP_CTRL_LEFT)) selectedPart--;
            if ((pad.Buttons & PSP_CTRL_RIGHT) && !(prevButtons & PSP_CTRL_RIGHT)) selectedPart++;
            if (selectedPart < -1) selectedPart = -1; 
            if (selectedPart >= 9) selectedPart = 8;

            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (selectedPart == -1) { 
                    if (antennaBroken) { antennaBroken = 0; antennaEmpty = 1; }
                    else if (antennaEmpty) { antennaEmpty = 0; antennaBroken = 0; fixedCount++; }
                } else {
                    if (broken[selectedPart]) { broken[selectedPart] = 0; empty[selectedPart] = 1; } 
                    else if (empty[selectedPart]) { empty[selectedPart] = 0; broken[selectedPart] = 0; fixedCount++; } 
                }
            }
            
            if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) {
                if (selectedPart == -1) {
                    if (!antennaBroken && !antennaEmpty) { state = 4; comboLength = 4; generateCombo(combo, comboLength); miniGameIndex = 0; }
                } else {
                    if (!broken[selectedPart] && !empty[selectedPart]) { state = 4; comboLength = 4; generateCombo(combo, comboLength); miniGameIndex = 0; }
                }
            }

            // ПЕРЕХОД К СБОРКЕ (Круг)
            if (fixedCount >= partsToFix) {
                if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) {
                    state = 5; comboLength = 6; generateCombo(combo, comboLength); miniGameIndex = 0;
                }
            }
        } 
        else if (state == 4) { 
            if (showFail > 0) {
                showFail--;
                if (showFail == 0) { generateCombo(combo, comboLength); miniGameIndex = 0; }
            } else {
                int pressed = -1;
                if ((pad.Buttons & PSP_CTRL_CROSS) && !(prevButtons & PSP_CTRL_CROSS)) pressed = 0;
                if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) pressed = 1;
                if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) pressed = 2;
                if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) pressed = 3;
                if (pressed != -1) {
                    if (pressed == combo[miniGameIndex]) {
                        miniGameIndex++;
                        if (miniGameIndex >= comboLength) { 
                            if (comboLength == 6) state = 2; 
                            else state = 3; 
                        } 
                    } else { showFail = 60; }
                }
            }
        }
        else if (state == 5) { // Финальная сборка
            if (showFail > 0) {
                showFail--;
                if (showFail == 0) { generateCombo(combo, comboLength); miniGameIndex = 0; }
            } else {
                int pressed = -1;
                if ((pad.Buttons & PSP_CTRL_CROSS) && !(prevButtons & PSP_CTRL_CROSS)) pressed = 0;
                if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) pressed = 1;
                if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) pressed = 2;
                if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) pressed = 3;
                if (pressed != -1) {
                    if (pressed == combo[miniGameIndex]) {
                        miniGameIndex++;
                        if (miniGameIndex >= comboLength) { state = 6; } 
                    } else { showFail = 60; }
                }
            }
        }
        else if (state == 6) { 
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                state = 0; fixedCount = 0; holdingImplant = 0;
            }
        }

        prevButtons = pad.Buttons;

        // --- РЕНДЕР ---
        drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF1A1A1A);
        drawRect(0, 80, SCREEN_WIDTH, 150, 0xFF2A2A2A);
        for(int i=0; i<SCREEN_WIDTH; i+=40) drawRect(i, 80, 2, 150, 0xFF222222);
        
        drawRect(0, 0, SCREEN_WIDTH, 30, 0xFF0A0A0A);
        drawRect(0, 30, SCREEN_WIDTH, 2, 0xFF00FFFF);
        drawTextOutlined("РИПЕРДОК", 10, 8, 0xFF00FFFF);
        
        if (state == 0) { 
            drawRect(50, 100, 100, 80, 0xFF111111); 
            if (!holdingImplant) { drawPart(0, 80, 120, 1); drawTextOutlined("КЛИЕНТ ЖДЕТ", 70, 70, 0xFFFFFFFF); }
            else { drawPart(0, cursorX, cursorY, 1); }
            drawTextOutlined("НАВЕДИСЬ НА ЧИП И НАЖМИ КВАДРАТ", 80, 240, 0xFFAAAAAA);
        }
        else if (state == 1) { 
            drawTextOutlined("НАЖМИ КВАДРАТ ЧТОБЫ РАЗОБРАТЬ", 100, 50, 0xFFFFFFFF);
            drawRect(225, 130, 30, 30, 0xFF222222); 
        }
        else if (state == 2) { 
            drawTextOutlined("ДИАГНОСТИКА...", SCREEN_WIDTH/2 - 60, 100, 0xFFFFFF00);
            drawRect(SCREEN_WIDTH/2 - 100, 130, 200, 10, 0xFF333333);
            drawRect(SCREEN_WIDTH/2 - 100, 130, diagTimer * 2, 10, 0xFF00FFFF);
        }
        else if (state == 3) { 
            drawTextOutlined("ЗАМЕНИ СЛОМАННЫЕ ДЕТАЛИ", 120, 40, 0xFFFFFFFF);
            int cx = 180, cy = 90;
            drawRect(cx - 10, cy - 10, 130, 130, 0xFF111111);
            for(int y=0; y<3; y++) {
                for(int x=0; x<3; x++) {
                    int idx = y*3 + x;
                    int px = cx + x*40;
                    int py = cy + y*40;
                    if (empty[idx]) { drawRect(px, py, 26, 26, 0xFF000000); }
                    else { drawPart(parts[idx], px, py, broken[idx]); }
                }
            }
            if (antennaEmpty) { drawRect(cx + 60, cy - 20, 4, 10, 0xFF000000); }
            else { drawAntenna(cx + 45, cy - 10, antennaBroken); }

            if (selectedPart == -1) drawRect(cx + 40, cy - 25, 30, 30, 0x5500FFFF);
            else {
                int selX = cx + (selectedPart % 3)*40;
                int selY = cy + (selectedPart / 3)*40;
                drawRect(selX - 2, selY - 2, 10, 2, 0xFF00FFFF);
                drawRect(selX - 2, selY - 2, 2, 10, 0xFF00FFFF);
                drawRect(selX + 18, selY - 2, 10, 2, 0xFF00FFFF);
                drawRect(selX + 26, selY - 2, 2, 10, 0xFF00FFFF);
                drawRect(selX - 2, selY + 26, 10, 2, 0xFF00FFFF);
                drawRect(selX - 2, selY + 18, 2, 10, 0xFF00FFFF);
                drawRect(selX + 18, selY + 26, 10, 2, 0xFF00FFFF);
                drawRect(selX + 26, selY + 18, 2, 10, 0xFF00FFFF);
            }

            drawTextOutlined("ПОЧИНЕНО:", 20, 50, 0xFFAAAAAA);
            drawRect(100, 50, fixedCount * 20, 10, 0xFF00FF00);
            
            // Подсказки внизу
            drawTextOutlined("ВЛЕВО/ВПРАВО: ВЫБОР", 10, 250, 0xFFFFFF00);
            drawTextOutlined("КВАДРАТ: СНЯТЬ/ПОСТАВИТЬ", 160, 250, 0xFFFFFF00);
            drawTextOutlined("ТРЕУГОЛЬНИК: ПРОШИТЬ", 340, 250, 0xFFFFFF00);

            if (fixedCount >= partsToFix) {
                drawTextOutlined("НАЖМИ КРУГ ДЛЯ СБОРКИ", 160, 210, 0xFF00FF00);
            }
        }
        else if (state == 4) { 
            drawTextOutlined("ПРОШИВКА ДЕТАЛИ", SCREEN_WIDTH/2 - 60, 60, 0xFFFFFF00);
            if (showFail > 0) { drawTextOutlined("ОШИБКА", SCREEN_WIDTH/2 - 30, 120, 0xFFFF0000); }
            else {
                for (int i = 0; i < comboLength; i++) {
                    int cx = 110 + i * 40, cy = 100;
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
            drawTextOutlined("ПОВТОРИ КОМБИНАЦИЮ КНОПОК", 100, 240, 0xFFAAAAAA);
        }
        else if (state == 5) { 
            drawTextOutlined("СБОРКА ИМПЛАНТА", SCREEN_WIDTH/2 - 60, 60, 0xFFFFFF00);
            if (showFail > 0) { drawTextOutlined("ОШИБКА", SCREEN_WIDTH/2 - 30, 120, 0xFFFF0000); }
            else {
                for (int i = 0; i < comboLength; i++) {
                    int cx = 110 + i * 40, cy = 100;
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
            drawTextOutlined("СОБЕРИ ВСЕ КОМПОНЕНТЫ (6 КНОПОК)", 100, 240, 0xFFAAAAAA);
        }
        else if (state == 6) { 
            drawTextOutlined("ИМПЛАНТ ГОТОВ!", 160, 60, 0xFF00FF00);
            drawRect(210, 100, 30, 30, 0xFF222222); drawAntenna(210, 100, 0);
            drawTextOutlined("КЛИЕНТ ДОВОЛЕН", 160, 180, 0xFFFFFFFF);
            drawTextOutlined("НАЖМИ КВАДРАТ ДЛЯ НОВОГО ЗАКАЗА", 100, 240, 0xFFAAAAAA);
        }

        drawRect(cursorX - 2, cursorY - 2, 5, 5, 0xFFFF00FF);
        drawRect(cursorX - 1, cursorY - 1, 3, 3, 0xFFFFFFFF);

        sceDisplayWaitVblankStart();
    }
    return 0;
}
