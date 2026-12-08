#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>
#include "texture.h" // ТУТ НАША ТЕКСТУРА

PSP_MODULE_INFO("Night City Ripperdoc", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

static unsigned int __attribute__((aligned(16))) list[65536];
static unsigned int __attribute__((aligned(16))) framebuffer[BUF_WIDTH * SCREEN_HEIGHT];

struct Vertex {
    float u, v;
    unsigned int color;
    float x, y, z;
};

void drawTexturedRect(float x, float y, float w, float h, unsigned int color) {
    Vertex *v = (Vertex*)sceGuGetMemory(6 * sizeof(Vertex));
    v[0] = (Vertex){0.0f, 0.0f, color, x, y, 0};
    v[1] = (Vertex){1.0f, 0.0f, color, x+w, y, 0};
    v[2] = (Vertex){0.0f, 1.0f, color, x, y+h, 0};
    v[3] = (Vertex){1.0f, 0.0f, color, x+w, y, 0};
    v[4] = (Vertex){1.0f, 1.0f, color, x+w, y+h, 0};
    v[5] = (Vertex){0.0f, 1.0f, color, x, y+h, 0};
    sceGuDrawArray(GU_TRIANGLES, GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_3D, 6, 0, v);
}

void drawRect(float x, float y, float w, float h, unsigned int color) {
    Vertex *v = (Vertex*)sceGuGetMemory(6 * sizeof(Vertex));
    v[0] = (Vertex){0, 0, color, x, y, 0};
    v[1] = (Vertex){0, 0, color, x+w, y, 0};
    v[2] = (Vertex){0, 0, color, x, y+h, 0};
    v[3] = (Vertex){0, 0, color, x+w, y, 0};
    v[4] = (Vertex){0, 0, color, x+w, y+h, 0};
    v[5] = (Vertex){0, 0, color, x, y+h, 0};
    sceGuDrawArray(GU_TRIANGLES, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_3D, 6, 0, v);
}

int main() {
    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    
    sceGuDrawBuffer(GU_PSM_8888, framebuffer, BUF_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT, framebuffer, BUF_WIDTH);
    
    sceGuOffset(2048 - (SCREEN_WIDTH / 2), 2048 - (SCREEN_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_BLEND);
    
    // Загружаем нашу текстуру из texture.h
    sceGuTexMode(GU_PSM_8888, 0, 0, 0);
    sceGuTexImage(0, TEX_WIDTH, TEX_HEIGHT, TEX_WIDTH, wood_texture);
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR); // Сглаживание для мягкости
    
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    while (1) {
        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xFF222222); 
        sceGuClear(GU_COLOR_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumOrtho(0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, -1, 1);
        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        // 1. Стол (текстура дерева)
        sceGuEnable(GU_TEXTURE_2D);
        drawTexturedRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFFFFFFFF);

        // 2. Синий презент
        sceGuDisable(GU_TEXTURE_2D); // Выключаем текстуру, чтобы был ровный цвет
        drawRect(SCREEN_WIDTH/2 - 60, SCREEN_HEIGHT/2 - 60, 120, 120, 0xFFFFFF00); // Желтая рамка
        drawRect(SCREEN_WIDTH/2 - 55, SCREEN_HEIGHT/2 - 55, 110, 110, 0xFF0000FF); // Синий презент

        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }
    return 0;
}
