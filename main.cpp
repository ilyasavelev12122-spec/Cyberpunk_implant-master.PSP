#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <pspgum.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

PSP_MODULE_INFO("Night City Ripperdoc", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

static unsigned int __attribute__((aligned(16))) list[65536];
static unsigned int __attribute__((aligned(16))) framebuffer[2][BUF_WIDTH * SCREEN_HEIGHT];
static unsigned int __attribute__((aligned(16))) zbuffer[BUF_WIDTH * SCREEN_HEIGHT];

struct Vertex {
    unsigned int color;
    float x, y, z;
};

// Рисуем цветной прямоугольник (2D). Без текстур, без прозрачности.
void drawRect(float x, float y, float w, float h, unsigned int color) {
    Vertex *v = (Vertex*)sceGuGetMemory(6 * sizeof(Vertex));
    v[0] = (Vertex){color, x, y, 0};
    v[1] = (Vertex){color, x+w, y, 0};
    v[2] = (Vertex){color, x, y+h, 0};
    v[3] = (Vertex){color, x+w, y, 0};
    v[4] = (Vertex){color, x+w, y+h, 0};
    v[5] = (Vertex){color, x, y+h, 0};
    sceGuDrawArray(GU_TRIANGLES, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_3D, 6, 0, v);
}

// Рисуем цифры (сегментами)
void drawDigit(int num, float x, float y, float size, unsigned int color) {
    const int segments[10][7] = {
        {1,1,1,1,1,1,0}, {0,1,1,0,0,0,0}, {1,1,0,1,1,0,1}, {1,1,1,1,0,0,1}, {0,1,1,0,0,1,1},
        {1,0,1,1,0,1,1}, {1,0,1,1,1,1,1}, {1,1,1,0,0,0,0}, {1,1,1,1,1,1,1}, {1,1,1,1,0,1,1}
    };
    float t = size / 5.0f;
    if (segments[num][0]) drawRect(x, y+size-t, size, t, color);
    if (segments[num][1]) drawRect(x+size-t, y+size/2, t, size/2, color);
    if (segments[num][2]) drawRect(x+size-t, y, t, size/2, color);
    if (segments[num][3]) drawRect(x, y, size, t, color);
    if (segments[num][4]) drawRect(x, y, t, size/2, color);
    if (segments[num][5]) drawRect(x, y+size/2, t, size/2, color);
    if (segments[num][6]) drawRect(x, y+size/2-t/2, size, t, color);
}

void drawNumber(long long num, float x, float y, float size, unsigned int color) {
    char buf[32];
    sprintf(buf, "%lld", num);
    for (int i = 0; i < (int)strlen(buf); i++) {
        drawDigit(buf[i] - '0', x + i * (size + 2), y, size, color);
    }
}

int main() {
    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    
    // Инициализация буферов
    sceGuDrawBuffer(GU_PSM_8888, framebuffer[0], BUF_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT, framebuffer[1], BUF_WIDTH);
    sceGuDepthBuffer(zbuffer, BUF_WIDTH);
    
    sceGuOffset(2048 - (SCREEN_WIDTH / 2), 2048 - (SCREEN_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    
    // ВАЖНО ДЛЯ VULKAN: отключаем тест глубины и блендинг для 2D
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_BLEND);
    
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;

    long long eddies = 0;
    int implantsInstalled = 0;
    int autoInstallers = 0;
    int softwareLevel = 1;
    float installProgress = 0.0f;
    int installing = 0;
    int prevButtons = 0;
    int frameCounter = 0;

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        frameCounter++;

        if ((pad.Buttons & PSP_CTRL_CROSS) && !(prevButtons & PSP_CTRL_CROSS)) {
            if (!installing) { installing = 1; installProgress = 0.0f; }
        }

        if (installing) {
            if (pad.Buttons & PSP_CTRL_CROSS) {
                installProgress += 0.02f;
                if (installProgress >= 1.0f) {
                    installing = 0;
                    implantsInstalled++;
                    eddies += 10 * softwareLevel;
                }
            } else {
                installing = 0; installProgress = 0.0f;
            }
        }

        if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
            if (eddies >= 50) { eddies -= 50; autoInstallers++; }
        }

        if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) {
            int cost = 100 * softwareLevel;
            if (eddies >= cost) { eddies -= cost; softwareLevel++; }
        }

        if (frameCounter >= 60) {
            frameCounter = 0;
            eddies += autoInstallers * 2;
        }

        prevButtons = pad.Buttons;

        // --- РЕНДЕР ---
        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xFF0A0A14); 
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

        // Строго 2D ортографическая проекция
        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumOrtho(0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, -1, 1);
        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();
        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        // 1. Верхняя панель
        drawRect(0, 0, SCREEN_WIDTH, 50, 0xFF222233);
        drawRect(0, 48, SCREEN_WIDTH, 2, 0xFF00FFFF); 
        drawNumber(eddies, 10, 10, 24, 0xFF00FFFF);

        // 2. Центральная зона
        drawRect(SCREEN_WIDTH/2 - 80, 70, 160, 120, 0xFF00FF00); 
        drawRect(SCREEN_WIDTH/2 - 75, 75, 150, 110, 0xFF111122); 

        if (installing) {
            drawRect(SCREEN_WIDTH/2 - 70, 170, 140, 10, 0xFF333333); 
            drawRect(SCREEN_WIDTH/2 - 70, 170, (int)(140 * installProgress), 10, 0xFFFFFF00); 
        } else {
            drawRect(SCREEN_WIDTH/2 - 60, 120, 120, 20, 0xFF444455); 
            drawDigit(1, SCREEN_WIDTH/2 - 10, 125, 10, 0xFFFFFFFF); 
        }

        // 3. Нижняя панель
        drawRect(20, 210, 200, 50, 0xFF00AAFF); 
        drawRect(25, 215, 190, 40, 0xFF0A1A2A); 
        drawRect(30, 225, 30, 20, 0xFFFFFFFF); 
        drawDigit(2, 80, 220, 20, 0xFFFFFFFF); 
        drawNumber(autoInstallers, 120, 220, 16, 0xFF00AAFF);
        
        drawRect(260, 210, 200, 50, 0xFFAA00FF); 
        drawRect(265, 215, 190, 40, 0xFF1A0A2A); 
        drawRect(270, 225, 30, 20, 0xFFFFFFFF); 
        drawDigit(3, 320, 220, 20, 0xFFFFFFFF); 
        drawNumber(softwareLevel, 360, 220, 16, 0xFFAA00FF);

        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    sceGuDisplay(GU_FALSE);
    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
