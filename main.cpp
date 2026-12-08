#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>
#include <pspctrl.h>

PSP_MODULE_INFO("Night City Ripperdoc", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

static unsigned int __attribute__((aligned(16))) list[65536];
static unsigned int __attribute__((aligned(16))) framebuffer[2][BUF_WIDTH * SCREEN_HEIGHT];

struct Vertex {
    unsigned int color;
    float x, y, z;
};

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

// Шрифт (только для нужных символов)
unsigned char font8x8[256][8] = {
    [' '] = {0,0,0,0,0,0,0,0},
    ['Э'] = {0x3C, 0x42, 0x02, 0x1E, 0x02, 0x42, 0x3C, 0x00},
    ['т'] = {0x00, 0x00, 0x7E, 0x18, 0x18, 0x18, 0x18, 0x00},
    ['о'] = {0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x3C, 0x00},
    [' '] = {0,0,0,0,0,0,0,0},
    ['т'] = {0x00, 0x00, 0x7E, 0x18, 0x18, 0x18, 0x18, 0x00},
    ['в'] = {0x00, 0x00, 0x7C, 0x42, 0x7C, 0x42, 0x7C, 0x00},
    ['о'] = {0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x3C, 0x00},
    ['й'] = {0x24, 0x00, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x00},
    [' '] = {0,0,0,0,0,0,0,0},
    ['1'] = {0x08, 0x18, 0x08, 0x08, 0x08, 0x08, 0x1C, 0x00},
    [' '] = {0,0,0,0,0,0,0,0},
    ['д'] = {0x00, 0x00, 0x1C, 0x24, 0x24, 0x7E, 0x42, 0x00},
    ['е'] = {0x00, 0x00, 0x3C, 0x42, 0x7E, 0x40, 0x3C, 0x00},
    ['н'] = {0x00, 0x00, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x00},
    ['ь'] = {0x00, 0x00, 0x40, 0x7C, 0x42, 0x42, 0x7C, 0x00},
    [' '] = {0,0,0,0,0,0,0,0},
    ['Н'] = {0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00},
    ['Е'] = {0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x7E, 0x00},
    [' '] = {0,0,0,0,0,0,0,0},
    ['Н'] = {0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00},
    ['А'] = {0x18, 0x24, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x00},
    ['Л'] = {0x1C, 0x24, 0x24, 0x24, 0x24, 0x24, 0x44, 0x00},
    ['О'] = {0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00},
    ['Ж'] = {0x36, 0x36, 0x36, 0x1C, 0x36, 0x36, 0x36, 0x00},
    ['А'] = {0x18, 0x24, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x00},
    ['Й'] = {0x24, 0x42, 0x46, 0x4A, 0x52, 0x62, 0x42, 0x00},
};

void drawChar(char c, float x, float y, float scale, unsigned int color) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (font8x8[(int)c][row] & (1 << (7 - col))) {
                drawRect(x + col * scale, y + row * scale, scale, scale, color);
            }
        }
    }
}

void drawText(const char *text, float x, float y, float scale, unsigned int color) {
    while (*text) {
        if (*text == '\n') {
            y += 8 * scale + 4;
        } else {
            drawChar(*text, x, y, scale, color);
            x += 8 * scale;
        }
        text++;
    }
}

int main() {
    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, framebuffer[0], BUF_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT, framebuffer[1], BUF_WIDTH);
    sceGuOffset(2048 - (SCREEN_WIDTH / 2), 2048 - (SCREEN_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_BLEND);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    while (1) {
        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xFF444444); // Серый
        sceGuClear(GU_COLOR_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumOrtho(0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, -1, 1);
        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        // 1. Серый стол
        drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF555555);
        
        // 2. Синий презент
        drawRect(SCREEN_WIDTH/2 - 30, 100, 60, 60, 0xFF0000FF);

        // 3. Текст
        drawText("ЭТО ТВОЙ 1 ДЕНЬ", 40, 200, 2.0f, 0xFFFFFFFF);
        drawText("НЕ НАЛОЖАЙ", 120, 230, 2.0f, 0xFFFFFFFF);

        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }
    return 0;
}
