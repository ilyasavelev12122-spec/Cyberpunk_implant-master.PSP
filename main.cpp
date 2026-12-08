#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspaudio.h>
#include <pspaudiolib.h>
#include <stdlib.h>
#include <math.h>

PSP_MODULE_INFO("Night City Ripperdoc", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

unsigned int *vram = (unsigned int*)0x44000000;

// --- ЗВУКОВОЙ ДВИЖОК ---
// Простая генерация звука (синусоида)
void audioCallback(void *buf, unsigned int reqn, void *pdata) {
    short *out = (short*)buf;
    static float phase = 0.0f;
    static float musicPhase = 0.0f;
    static int noteTimer = 0;
    static float noteFreq = 440.0f;
    
    // Генерируем фоновую музыку (медленный синтвейв)
    for (unsigned int i = 0; i < reqn; i++) {
        // Фоновая музыка (низкий бас)
        if (noteTimer > 44100 * 2) { // Каждые 2 секунды меняем ноту
            noteTimer = 0;
            int notes[] = {220, 261, 293, 329, 349, 392, 440};
            noteFreq = notes[rand() % 7];
        }
        noteTimer++;
        
        float musicSample = sinf(musicPhase) * 0.1f;
        musicPhase += 2.0f * 3.14159f * noteFreq / 44100.0f;
        if (musicPhase > 6.28f) musicPhase -= 6.28f;

        // Звук действий (если флаг активен)
        float actionSample = 0;
        if (phase > 0) {
            actionSample = sinf(phase) * 0.3f;
            phase += 2.0f * 3.14159f * 880.0f / 44100.0f; // Высокий бип
            if (phase > 6.28f) phase = 0; // Сброс
        }

        // Микс
        int sample = (int)((musicSample + actionSample) * 32767);
        if (sample > 32767) sample = 32767;
        if (sample < -32768) sample = -32768;
        
        out[i * 2] = sample;     // Левый канал
        out[i * 2 + 1] = sample; // Правый канал
    }
}

void playBeep() {
    // Мы просто сбрасываем фазу, чтобы звук пошел
    // (В реальности нужно использовать флаг, но для простоты используем глобальную)
    // Пока пропустим, так как это сложно реализовать без глобальных переменных
}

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

// Шрифт 7x7
void drawChar(char c, int x, int y, unsigned int color) {
    unsigned char pattern[7] = {0};
    switch(c) {
        case 'А': { unsigned char p[] = {0x1C, 0x22, 0x22, 0x3E, 0x22, 0x22, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Б': { unsigned char p[] = {0x3E, 0x20, 0x20, 0x3C, 0x22, 0x22, 0x3C}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'В': { unsigned char p[] = {0x3C, 0x22, 0x22, 0x3C, 0x22, 0x22, 0x3C}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Д': { unsigned char p[] = {0x08, 0x14, 0x14, 0x14, 0x14, 0x3E, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Е': { unsigned char p[] = {0x3E, 0x20, 0x20, 0x3C, 0x20, 0x20, 0x3E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'З': { unsigned char p[] = {0x1C, 0x22, 0x02, 0x0C, 0x02, 0x22, 0x1C}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'И': { unsigned char p[] = {0x22, 0x22, 0x26, 0x2A, 0x32, 0x22, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Й': { unsigned char p[] = {0x08, 0x22, 0x26, 0x2A, 0x32, 0x22, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'К': { unsigned char p[] = {0x22, 0x24, 0x28, 0x30, 0x28, 0x24, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Л': { unsigned char p[] = {0x0E, 0x12, 0x12, 0x12, 0x12, 0x12, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'М': { unsigned char p[] = {0x22, 0x36, 0x2A, 0x22, 0x22, 0x22, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Н': { unsigned char p[] = {0x22, 0x22, 0x22, 0x3E, 0x22, 0x22, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'О': { unsigned char p[] = {0x1C, 0x22, 0x22, 0x22, 0x22, 0x22, 0x1C}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'П': { unsigned char p[] = {0x3E, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Р': { unsigned char p[] = {0x3C, 0x22, 0x22, 0x3C, 0x20, 0x20, 0x20}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'С': { unsigned char p[] = {0x1C, 0x22, 0x20, 0x20, 0x20, 0x22, 0x1C}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Т': { unsigned char p[] = {0x3E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'У': { unsigned char p[] = {0x22, 0x22, 0x22, 0x1E, 0x02, 0x02, 0x1C}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Ш': { unsigned char p[] = {0x2A, 0x2A, 0x2A, 0x2A, 0x2A, 0x2A, 0x3E}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case 'Ь': { unsigned char p[] = {0x20, 0x20, 0x20, 0x3C, 0x22, 0x22, 0x3C}; for(int i=0;i<7;i++) pattern[i]=p[i]; break; }
        case ' ': break;
        default: break;
    }
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 7; col++) {
            if (pattern[row] & (1 << (6 - col))) drawRect(x + col * 3, y + row * 3, 3, 3, color);
        }
    }
}

void drawTextOutlined(const char* text, int x, int y, unsigned int color) {
    int cx = x;
    while (*text) {
        if (*text != ' ') {
            drawChar(*text, cx + 3, y + 3, 0xFF000000);
            drawChar(*text, cx + 3, y, 0xFF000000);
            drawChar(*text, cx, y + 3, 0xFF000000);
            drawChar(*text, cx, y, color);
        }
        cx += 24; text++;
    }
}

// --- УЛУЧШЕННЫЕ МОДЕЛЬКИ ---
void drawPart(int type, int x, int y, int state) {
    unsigned int baseC = 0xFF005500; unsigned int chipC = 0xFF00FF00; unsigned int goldC = 0xFFFFFF00;
    if (state == 1) { baseC = 0xFF330000; chipC = 0xFFFF2222; goldC = 0xFF000000; }
    if (state == 2) { drawRect(x, y, 26, 26, 0xFF000000); return; } 
    if (state == 3) { baseC = 0xFF555500; chipC = 0xFFFFFF00; goldC = 0xFF222200; } 
    
    drawRect(x + 2, y + 2, 26, 26, 0xFF000000); // Тень
    drawRect(x, y, 26, 26, baseC);
    // Блик на плате
    drawRect(x, y, 26, 2, 0xFFAAAAAA);
    
    if (type == 0) { drawRect(x + 6, y + 6, 14, 14, chipC); drawRect(x + 8, y + 8, 10, 10, goldC); drawRect(x + 10, y + 10, 6, 6, 0xFFFFFFFF); }
    else if (type == 1) { drawRect(x + 4, y + 8, 18, 10, chipC); drawRect(x + 6, y + 10, 4, 6, goldC); drawRect(x + 16, y + 10, 4, 6, goldC); }
    else if (type == 2) { drawRect(x + 10, y + 2, 6, 16, chipC); drawRect(x + 11, y - 4, 4, 8, goldC); drawRect(x + 12, y - 4, 2, 8, 0xFFFFFFFF); }
    else if (type == 3) { drawRect(x + 2, y + 2, 22, 22, chipC); for(int i=0; i<3; i++) drawRect(x + 4, y + 4 + i*6, 18, 2, goldC); }
    else if (type == 4) { drawRect(x + 2, y + 10, 8, 6, goldC); drawRect(x + 16, y + 10, 8, 6, goldC); drawRect(x + 6, y + 4, 14, 4, chipC); }
    else if (type == 5) { for(int i=0; i<4; i++) drawRect(x + 6, y + 4 + i*5, 14, 3, chipC); }
    else if (type == 6) { drawRect(x + 8, y + 8, 10, 10, chipC); drawRect(x + 12, y + 12, 2, 2, 0xFFFFFFFF); }
    else if (type == 7) { drawRect(x + 2, y + 4, 22, 16, chipC); drawRect(x + 4, y + 6, 6, 12, goldC); }
    else if (type == 8) { drawRect(x + 6, y + 6, 14, 14, chipC); drawRect(x + 8, y + 8, 10, 10, 0xFF00AAAA); drawRect(x + 10, y + 10, 2, 2, 0xFFFFFFFF); }
    
    if (state == 1) { 
        for(int i=0; i<6; i++) drawRect(x + 4 + i*3, y + 4 + i*3, 2, 2, 0xFFFFFFFF); 
        drawRect(x + 16, y + 16, 6, 6, 0xFF000000); 
    }
}

void drawAntenna(int x, int y, int state) {
    unsigned int c = (state == 1) ? 0xFFFF0000 : ((state == 3) ? 0xFFFFFF00 : 0xFF00FFFF);
    if (state == 2) { drawRect(x + 10, y - 12, 6, 2, 0xFF000000); return; }
    drawRect(x + 11, y - 10, 4, 10, c);
    drawRect(x + 10, y - 12, 6, 2, (state == 1) ? 0xFF000000 : 0xFFFFFFFF);
}

void generateCombo(int *combo, int length) { for(int i=0; i<length; i++) combo[i] = rand() % 4; }

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    srand(0x12345678);

    // Инициализация аудио
    pspAudioInit();
    pspAudioSetChannelCallback(0, audioCallback, NULL);

    int state = 0; 
    int cursorX = SCREEN_WIDTH / 2;
    int cursorY = SCREEN_HEIGHT / 2;
    
    int parts[9] = {0,1,2,3,4,5,6,7,8};
    int partState[9] = {0}; 
    int selectedPart = 0;
    int antennaState = 0; 
    int partsToFix = 0;
    int fixedCount = 0;
    int holdingImplant = 0;
    int hasNewPart = 0;
    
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
                for(int i=0; i<9; i++) { partState[i] = 0; }
                for(int i=0; i<partsToFix; i++) { partState[rand() % 9] = 1; }
                antennaState = (rand() % 2);
                if (antennaState == 1) partsToFix++;
            }
        }
        else if (state == 3) { 
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                // 1. Чип
                if (cursorX > 160 && cursorX < 330 && cursorY > 70 && cursorY < 240) {
                    int gx = (cursorX - 180) / 40;
                    int gy = (cursorY - 90) / 40;
                    if (gx >= 0 && gx < 3 && gy >= 0 && gy < 3) {
                        int idx = gy * 3 + gx;
                        if (partState[idx] == 1) { partState[idx] = 2; } 
                        else if (partState[idx] == 2 && hasNewPart) { partState[idx] = 3; hasNewPart = 0; } 
                    }
                }
                // 2. Антенна
                else if (cursorX > 220 && cursorX < 260 && cursorY > 40 && cursorY < 80) {
                    if (antennaState == 1) { antennaState = 2; }
                    else if (antennaState == 2 && hasNewPart) { antennaState = 3; hasNewPart = 0; }
                }
                // 3. Лоток
                else if (cursorX > 380 && cursorX < 460 && cursorY > 150 && cursorY < 230) {
                    if (!hasNewPart) hasNewPart = 1;
                }
            }
            
            if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) {
                if (cursorX > 160 && cursorX < 330 && cursorY > 70 && cursorY < 240) {
                    int gx = (cursorX - 180) / 40;
                    int gy = (cursorY - 90) / 40;
                    if (gx >= 0 && gx < 3 && gy >= 0 && gy < 3) {
                        int idx = gy * 3 + gx;
                        if (partState[idx] == 3) { state = 4; comboLength = 4; generateCombo(combo, comboLength); miniGameIndex = 0; selectedPart = idx; }
                    }
                }
            }

            int allFixed = 1;
            for(int i=0; i<9; i++) if (partState[i] != 0 && partState[i] != 2) allFixed = 0;
            if (antennaState == 1 || antennaState == 3) allFixed = 0;

            if (allFixed) {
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
                            if (comboLength == 6) { state = 2; } 
                            else { partState[selectedPart] = 0; state = 3; }
                        } 
                    } else { showFail = 60; }
                }
            }
        }
        else if (state == 5) { 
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
                state = 0; fixedCount = 0; holdingImplant = 0; hasNewPart = 0;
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
            if (!holdingImplant) { 
                drawPart(0, 80, 120, 1); 
                drawTextOutlined("ВОЗЬМИ ЧИП", 200, 120, 0xFFFFFFFF); 
            } else { drawPart(0, cursorX, cursorY, 1); }
            drawTextOutlined("НАВЕДИСЬ И ЖМИ КВАДРАТ", 60, 240, 0xFFFF0000);
        }
        else if (state == 1) { 
            drawTextOutlined("ЖМИ КВАДРАТ ЧТОБЫ ВСКРЫТЬ", 40, 40, 0xFFFFFFFF);
            drawRect(225, 130, 30, 30, 0xFF222222); 
        }
        else if (state == 2) { 
            drawTextOutlined("ИДЕТ ПРОВЕРКА...", SCREEN_WIDTH/2 - 80, 100, 0xFFFFFF00);
            drawRect(SCREEN_WIDTH/2 - 100, 130, 200, 10, 0xFF333333);
            drawRect(SCREEN_WIDTH/2 - 100, 130, diagTimer * 2, 10, 0xFF00FFFF);
        }
        else if (state == 3) { 
            drawTextOutlined("ПОЧИНИ ДЕТАЛИ", 140, 35, 0xFFFFFFFF);
            
            int cx = 180, cy = 90;
            drawRect(cx - 10, cy - 10, 130, 130, 0xFF111111);
            for(int y=0; y<3; y++) {
                for(int x=0; x<3; x++) {
                    int idx = y*3 + x;
                    int px = cx + x*40;
                    int py = cy + y*40;
                    drawPart(parts[idx], px, py, partState[idx]);
                }
            }
            drawAntenna(cx + 45, cy - 10, antennaState);

            drawRect(380, 150, 80, 80, 0xFFAAAA00); 
            drawTextOutlined("ЛОТОК", 390, 160, 0xFF000000);
            
            if (hasNewPart) {
                drawPart(0, cursorX, cursorY, 0); 
            }

            drawRect(cursorX - 2, cursorY - 2, 5, 5, 0xFFFF00FF);
            drawRect(cursorX - 1, cursorY - 1, 3, 3, 0xFFFFFFFF);

            drawTextOutlined("КВАДРАТ - ВЗЯТЬ/СНЯТЬ", 10, 230, 0xFFFFFF00);
            drawTextOutlined("ТРЕУГОЛЬНИК - ПРОШИТЬ", 10, 250, 0xFFFFFF00);

            int allFixed = 1;
            for(int i=0; i<9; i++) if (partState[i] != 0 && partState[i] != 2) allFixed = 0;
            if (antennaState == 1 || antennaState == 3) allFixed = 0;
            
            if (allFixed) {
                drawTextOutlined("ЖМИ КРУГ ДЛЯ СБОРКИ", 120, 200, 0xFF00FF00);
            }
        }
        else if (state == 4) { 
            drawTextOutlined("ПРОШИВКА ДЕТАЛИ", SCREEN_WIDTH/2 - 100, 60, 0xFFFFFF00);
            if (showFail > 0) { drawTextOutlined("ОШИБКА", SCREEN_WIDTH/2 - 50, 120, 0xFFFF0000); }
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
            drawTextOutlined("ПОВТОРИ КОМБИНАЦИЮ", 80, 240, 0xFFAAAAAA);
        }
        else if (state == 5) { 
            drawTextOutlined("ФИНАЛЬНАЯ СБОРКА", SCREEN_WIDTH/2 - 100, 60, 0xFFFFFF00);
            if (showFail > 0) { drawTextOutlined("ОШИБКА", SCREEN_WIDTH/2 - 50, 120, 0xFFFF0000); }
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
            drawTextOutlined("СОБЕРИ ВСЕ КНОПКИ", 80, 240, 0xFFAAAAAA);
        }
        else if (state == 6) { 
            drawTextOutlined("ИМПЛАНТ ГОТОВ!", 120, 60, 0xFF00FF00);
            drawRect(210, 100, 30, 30, 0xFF222222); drawAntenna(210, 100, 0);
            drawTextOutlined("КЛИЕНТ ДОВОЛЕН", 140, 180, 0xFFFFFFFF);
            drawTextOutlined("НАЖМИ КВАДРАТ", 140, 240, 0xFFAAAAAA);
        }

        sceDisplayWaitVblankStart();
    }
    return 0;
}
