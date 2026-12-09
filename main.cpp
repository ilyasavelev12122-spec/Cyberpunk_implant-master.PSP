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

// --- ЗВУК ---
void audioCallback(void *buf, unsigned int reqn, void *pdata) {
    short *out = (short*)buf;
    static float musicPhase = 0.0f;
    static int noteTimer = 0;
    static float noteFreq = 220.0f;
    
    for (unsigned int i = 0; i < reqn; i++) {
        if (noteTimer > 44100 * 3) { 
            noteTimer = 0;
            int notes[] = {110, 130, 146, 164, 174, 196, 220};
            noteFreq = notes[rand() % 7];
        }
        noteTimer++;
        
        float musicSample = sinf(musicPhase) * 0.04f;
        musicPhase += 2.0f * 3.14159f * noteFreq / 44100.0f;
        if (musicPhase > 6.28f) musicPhase -= 6.28f;

        int sample = (int)(musicSample * 32767);
        if (sample > 32767) sample = 32767;
        if (sample < -32768) sample = -32768;
        
        out[i * 2] = sample;
        out[i * 2 + 1] = sample;
    }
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

// --- МОДЕЛЬКИ ДЕТАЛЕЙ ---
void drawPart(int type, int x, int y, int state) {
    unsigned int baseC = 0xFF005500; unsigned int chipC = 0xFF00FF00; unsigned int goldC = 0xFFFFFF00;
    if (state == 1) { baseC = 0xFF330000; chipC = 0xFFFF2222; goldC = 0xFF000000; }
    if (state == 2) { drawRect(x, y, 26, 26, 0xFF000000); return; } 
    if (state == 3) { baseC = 0xFF555500; chipC = 0xFFFFFF00; goldC = 0xFF222200; } 
    
    drawRect(x + 2, y + 2, 26, 26, 0xFF000000); 
    drawRect(x, y, 26, 26, baseC);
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

// --- УНИКАЛЬНЫЕ МОДЕЛИ ИМПЛАНТОВ ---
void drawImplantModel(int type, int x, int y, int isBroken) {
    if (type == 0) { // Чип
        drawRect(x, y, 30, 30, isBroken ? 0xFF330000 : 0xFF005500);
        drawRect(x + 5, y + 5, 20, 20, isBroken ? 0xFFFF2222 : 0xFF00FF00);
        drawRect(x + 13, y - 10, 4, 10, isBroken ? 0xFFFF0000 : 0xFF00FFFF);
        if (isBroken) for(int i=0; i<5; i++) drawRect(x+5+i*4, y+5+i*4, 2, 2, 0xFFFFFFFF);
    } else if (type == 1) { // Глаз (Оптика)
        drawRect(x, y, 30, 30, isBroken ? 0xFF330000 : 0xFF333333);
        drawRect(x + 4, y + 4, 22, 22, 0xFF222222);
        drawRect(x + 8, y + 8, 14, 14, isBroken ? 0xFFFF0000 : 0xFF00FFFF);
        if (isBroken) drawRect(x+12, y+12, 6, 6, 0xFF000000);
    } else if (type == 2) { // Рука (Протез)
        drawRect(x + 5, y, 20, 15, isBroken ? 0xFF330000 : 0xFF555555);
        drawRect(x + 5, y + 15, 4, 15, isBroken ? 0xFF330000 : 0xFF555555);
        drawRect(x + 13, y + 15, 4, 15, isBroken ? 0xFF330000 : 0xFF555555);
        drawRect(x + 21, y + 15, 4, 15, isBroken ? 0xFF330000 : 0xFF555555);
        if (isBroken) drawRect(x+5, y+5, 20, 2, 0xFFFFFFFF);
    }
}

void drawSparks(int x, int y, int timer) {
    if (timer % 10 < 5) {
        drawRect(x + rand()%40 - 20, y + rand()%40 - 20, 2, 2, 0xFFFFFF00);
        drawRect(x + rand()%30 - 15, y + rand()%30 - 15, 2, 2, 0xFFFFA500);
        drawRect(x + rand()%50 - 25, y + rand()%50 - 25, 2, 2, 0xFFFFFFFF);
    }
}

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    srand(0x12345678);

    pspAudioInit();
    pspAudioSetChannelCallback(0, audioCallback, NULL);

    int state = 0; 
    int cursorX = SCREEN_WIDTH / 2;
    int cursorY = SCREEN_HEIGHT / 2;
    
    int implantType = 0; 
    int partState[12] = {0}; 
    int numParts = 9;
    int gridW = 3, gridH = 3;
    
    int antennaState = 0; 
    int partsToFix = 0;
    int hasNewPart = 0;
    
    int combo[6] = {0}; 
    int comboLength = 4;
    int miniGameIndex = 0;
    int showFail = 0;
    int prevButtons = 0;
    int diagTimer = 0;
    int sparkTimer = 0;
    
    int holdingFinished = 0;
    long eddies = 0; 
    int isBuildFromScratch = 0;
    int clientType = 0; 
    int animFrame = 0;

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        animFrame++;

        // Курсор двигается всегда (кроме мини-игр, где он не нужен)
        if (state != 4 && state != 5) {
            if (pad.Lx < 100 || (pad.Buttons & PSP_CTRL_LEFT)) cursorX -= 3;
            if (pad.Lx > 150 || (pad.Buttons & PSP_CTRL_RIGHT)) cursorX += 3;
            if (pad.Ly < 100 || (pad.Buttons & PSP_CTRL_UP)) cursorY -= 3;
            if (pad.Ly > 150 || (pad.Buttons & PSP_CTRL_DOWN)) cursorY += 3;
            if (cursorX < 10) cursorX = 10; 
            if (cursorX > SCREEN_WIDTH - 10) cursorX = SCREEN_WIDTH - 10;
            if (cursorY < 10) cursorY = 10; 
            if (cursorY > SCREEN_HEIGHT - 10) cursorY = SCREEN_HEIGHT - 10;
        }

        if (state == 0) { 
            // Окно приема: клиент тянет имплант
            if ((pad.Buttons & PSP_CTRL_CROSS) && !(prevButtons & PSP_CTRL_CROSS)) {
                isBuildFromScratch = (rand() % 100 < 20);
                clientType = rand() % 3;
                implantType = clientType;
                state = 1; // Имплант на столе
            }
        } 
        else if (state == 1) { 
            // Осмотр на столе. Жмем квадрат чтобы начать разбор
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                state = 4; comboLength = 6; for(int i=0; i<6; i++) combo[i] = rand()%4; miniGameIndex = 0;
            }
        } 
        else if (state == 2) { 
            diagTimer += 1; 
            if (diagTimer >= 200) { 
                state = 3; diagTimer = 0; 
                
                if (implantType == 0) { numParts = 9; gridW = 3; gridH = 3; }
                else if (implantType == 1) { numParts = 8; gridW = 4; gridH = 2; }
                else { numParts = 8; gridW = 2; gridH = 4; }
                
                if (isBuildFromScratch) {
                    for(int i=0; i<numParts; i++) partState[i] = 2; 
                    partsToFix = numParts;
                    antennaState = (implantType == 0) ? 2 : 0;
                    if (implantType == 0) partsToFix++;
                } else {
                    for(int i=0; i<numParts; i++) partState[i] = 0;
                    partsToFix = 2 + rand() % 4; 
                    for(int i=0; i<partsToFix; i++) {
                        int idx;
                        do { idx = rand() % numParts; } while (partState[idx] != 0);
                        partState[idx] = 1;
                    }
                    antennaState = 0;
                    if (implantType == 0) { 
                        antennaState = (rand() % 2);
                        if (antennaState == 1) partsToFix++;
                    }
                }
            }
        }
        else if (state == 3) { 
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorX > 160 && cursorX < 330 && cursorY > 70 && cursorY < 240) {
                    int gx = (cursorX - 180) / 40;
                    int gy = (cursorY - 90) / 40;
                    if (gx >= 0 && gx < gridW && gy >= 0 && gy < gridH) {
                        int idx = gy * gridW + gx;
                        if (partState[idx] == 1 && isBuildFromScratch == 0) { partState[idx] = 2; } 
                        else if (partState[idx] == 2 && hasNewPart) { partState[idx] = 3; hasNewPart = 0; } 
                    }
                }
                else if (implantType == 0 && cursorX > 220 && cursorX < 260 && cursorY > 40 && cursorY < 80) {
                    if (antennaState == 1) { antennaState = 2; }
                    else if (antennaState == 2 && hasNewPart) { antennaState = 0; hasNewPart = 0; }
                }
                else if (cursorX > 380 && cursorX < 460 && cursorY > 150 && cursorY < 230) {
                    if (!hasNewPart) hasNewPart = 1;
                }
            }
            
            if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) {
                if (cursorX > 160 && cursorX < 330 && cursorY > 70 && cursorY < 240) {
                    int gx = (cursorX - 180) / 40;
                    int gy = (cursorY - 90) / 40;
                    if (gx >= 0 && gx < gridW && gy >= 0 && gy < gridH) {
                        int idx = gy * gridW + gx;
                        if (partState[idx] == 3) { state = 4; comboLength = 4; for(int i=0; i<4; i++) combo[i] = rand()%4; miniGameIndex = 0; sparkTimer = 0; }
                    }
                }
            }

            int allFixed = 1;
            for(int i=0; i<numParts; i++) if (partState[i] == 2 || partState[i] == 3) allFixed = 0;
            if (implantType == 0 && antennaState == 2) allFixed = 0;

            if (allFixed) {
                if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) {
                    state = 5; comboLength = 6; for(int i=0; i<6; i++) combo[i] = rand()%4; miniGameIndex = 0;
                }
            }
        } 
        else if (state == 4) { 
            sparkTimer++;
            if (showFail > 0) {
                showFail--;
                if (showFail == 0) { for(int i=0; i<4; i++) combo[i] = rand()%4; miniGameIndex = 0; }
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
                            else { 
                                for(int i=0; i<numParts; i++) if(partState[i]==3) partState[i] = 0;
                                state = 3; 
                            }
                        } 
                    } else { showFail = 60; }
                }
            }
        }
        else if (state == 5) { 
            if (showFail > 0) {
                showFail--;
                if (showFail == 0) { for(int i=0; i<6; i++) combo[i] = rand()%4; miniGameIndex = 0; }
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
                            state = 6; 
                            holdingFinished = 0;
                            
                            int unflashed = 0;
                            for(int i=0; i<numParts; i++) if (partState[i] != 0) unflashed++;
                            
                            int basePrice = 100;
                            if (implantType == 0) basePrice = 150;
                            else if (implantType == 1) basePrice = 120;
                            
                            int earned = basePrice - (unflashed * 20);
                            if (earned < 0) earned = 0;
                            eddies += earned;
                        } 
                    } else { showFail = 60; }
                }
            }
        }
        else if (state == 6) { 
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (holdingFinished == 0) {
                    if (cursorX > 200 && cursorX < 280 && cursorY > 100 && cursorY < 180) holdingFinished = 1;
                } else if (holdingFinished == 1) {
                    if (cursorX < 100 && cursorY > 100 && cursorY < 200) {
                        state = 0; 
                    }
                }
            }
        }

        prevButtons = pad.Buttons;

        // --- РЕНДЕР ---
        if (state == 0 || state == 1) {
            // Атмосфера мастерской
            drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF0F0F12); // Темный фон
            
            // Окно приема (свет с улицы)
            drawRect(50, 40, 380, 200, 0xFF1A1A24); 
            drawRect(60, 50, 360, 180, 0xFF2A2A3A); // Само окно
            
            // Силуэт клиента
            drawRect(180, 60, 120, 160, 0xFF151515); // Тело
            drawRect(210, 40, 60, 60, 0xFF101010); // Голова
            
            // Рука, протягивающая имплант
            int handX = 300 + (animFrame % 20); // Легкая анимация руки
            drawRect(handX, 130, 40, 20, 0xFF101010); // Рукав
            
            if (state == 0) {
                drawImplantModel(clientType, handX + 30, 125, !isBuildFromScratch);
                drawTextOutlined("КЛИЕНТ ПРИНЕС ИМПЛАНТ", 120, 220, 0xFFFFFFFF);
                drawTextOutlined("НАЖМИТЕ X ЧТОБЫ ВЗЯТЬ", 130, 240, 0xFFFF0000);
            } else {
                // Имплант уже на столе
                drawRect(100, 80, 280, 150, 0xFF2A2A2A); // Стол
                drawImplantModel(clientType, 225, 130, !isBuildFromScratch);
                drawTextOutlined("НАЖМИ КВАДРАТ ЧТОБЫ РАЗОБРАТЬ", 60, 220, 0xFFFFFFFF);
            }
        } else {
            drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF1A1A1A);
            drawRect(0, 80, SCREEN_WIDTH, 150, 0xFF2A2A2A);
            for(int i=0; i<SCREEN_WIDTH; i+=40) drawRect(i, 80, 2, 150, 0xFF222222);
            
            drawRect(0, 0, SCREEN_WIDTH, 30, 0xFF0A0A0A);
            drawRect(0, 30, SCREEN_WIDTH, 2, 0xFF00FFFF);
            drawTextOutlined("РИПЕРДОК", 10, 8, 0xFF00FFFF);
            
            drawTextOutlined("$:", SCREEN_WIDTH - 100, 8, 0xFFFFFF00);
            int numDigits = 0; long temp = eddies;
            if (temp == 0) numDigits = 1; else while(temp>0){numDigits++; temp/=10;}
            drawRect(SCREEN_WIDTH - 70, 8, numDigits * 15, 20, 0xFFFFFF00);
            
            if (state == 2) { 
                drawTextOutlined("ИДЕТ ПРОВЕРКА...", SCREEN_WIDTH/2 - 80, 100, 0xFFFFFF00);
                drawRect(SCREEN_WIDTH/2 - 100, 130, 200, 10, 0xFF333333);
                drawRect(SCREEN_WIDTH/2 - 100, 130, diagTimer, 10, 0xFF00FFFF); 
            }
            else if (state == 3) { 
                drawTextOutlined("СОБЕРИ ИМПЛАНТ", 140, 35, 0xFFFFFFFF);
                
                int cx = 180, cy = 90;
                drawRect(cx - 10, cy - 10, (gridW * 40) + 10, (gridH * 40) + 10, 0xFF111111);
                for(int y=0; y<gridH; y++) {
                    for(int x=0; x<gridW; x++) {
                        int idx = y*gridW + x;
                        int px = cx + x*40;
                        int py = cy + y*40;
                        drawPart(idx % 9, px, py, partState[idx]);
                    }
                }
                
                if (implantType == 0) {
                    unsigned int c = (antennaState == 2) ? 0xFF555555 : 0xFF00FFFF;
                    drawRect(cx + (gridW*40)/2 - 5, cy - 20, 4, 10, c);
                }

                drawRect(380, 150, 80, 80, 0xFFAAAA00); 
                drawTextOutlined("ЛОТОК", 390, 160, 0xFF000000);
                
                if (hasNewPart) drawPart(0, cursorX, cursorY, 0); 

                drawRect(cursorX - 2, cursorY - 2, 5, 5, 0xFFFF00FF);
                drawRect(cursorX - 1, cursorY - 1, 3, 3, 0xFFFFFFFF);

                drawTextOutlined("КВАДРАТ - ВЗЯТЬ/ПОСТАВИТЬ", 10, 230, 0xFFFFFF00);
                drawTextOutlined("ТРЕУГОЛЬНИК - ПРОШИТЬ", 10, 250, 0xFFFFFF00);

                int allFixed = 1;
                for(int i=0; i<numParts; i++) if (partState[i] == 2 || partState[i] == 3) allFixed = 0;
                if (implantType == 0 && antennaState == 2) allFixed = 0;
                
                if (allFixed) drawTextOutlined("ЖМИ КРУГ ДЛЯ СБОРКИ", 120, 200, 0xFF00FF00);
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
                    drawSparks(240, 112, sparkTimer);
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
                
                if (holdingFinished == 0) {
                    drawImplantModel(implantType, 210, 100, 0);
                    drawTextOutlined("НАЖМИ КВАДРАТ ЧТОБЫ ВЗЯТЬ", 100, 200, 0xFFFFFFFF);
                } else {
                    drawImplantModel(implantType, cursorX, cursorY, 0);
                    drawTextOutlined("ОТДАЙ КЛИЕНТУ (ВЛЕВО)", 120, 200, 0xFFFF0000);
                }
                drawTextOutlined("КЛИЕНТ", 50, 80, 0xFFFFFFFF);
                drawRect(20, 100, 60, 100, 0xFF222222); 
            }
        }

        // Курсор виден всегда (кроме мини-игр)
        if (state != 4 && state != 5) {
            drawRect(cursorX - 2, cursorY - 2, 5, 5, 0xFFFF00FF);
            drawRect(cursorX - 1, cursorY - 1, 3, 3, 0xFFFFFFFF);
        }

        sceDisplayWaitVblankStart();
    }
    return 0;
}
