#include <pspkernel.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("Night City Ripperdoc", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUF_WIDTH 512

unsigned int *vram = (unsigned int*)0x44000000;

// Рисуем прямоугольник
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

// Минималистичная иконка: Чип (Процессор)
void drawChipIcon(int x, int y, unsigned int color) {
    drawRect(x + 4, y + 4, 8, 8, color); // Основа
    drawRect(x, y + 6, 12, 4, color);    // Контакты
    drawRect(x + 6, y, 4, 12, color);    // Контакты
}

// Минималистичная иконка: Глаз (Оптика)
void drawEyeIcon(int x, int y, unsigned int color) {
    drawRect(x, y + 4, 12, 4, color);    // Горизонтальная линия
    drawRect(x + 4, y + 2, 4, 8, color); // Зрачок
}

// Минималистичная иконка: Рука (Протез)
void drawArmIcon(int x, int y, unsigned int color) {
    drawRect(x + 2, y + 2, 8, 8, color); // Ладонь
    drawRect(x + 2, y, 4, 4, color);     // Палец 1
    drawRect(x + 8, y, 4, 4, color);     // Палец 2
}

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceDisplayWaitVblankStart();

    while (1) {
        // 1. Серый стол (фон) - заливаем темно-серым
        drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF2A2A2A);

        // 2. "Презент" - синий круг/квадрат в центре
        // Рисуем круг вручную (или квадрат со сглаженными краями)
        drawRect(SCREEN_WIDTH/2 - 50, SCREEN_HEIGHT/2 - 50, 100, 100, 0xFF003366);
        drawRect(SCREEN_WIDTH/2 - 40, SCREEN_HEIGHT/2 - 40, 80, 80, 0xFF0066CC);

        // 3. Верхняя панель (тёмная полоса)
        drawRect(0, 0, SCREEN_WIDTH, 40, 0xFF111111);
        // Наша иконка чипа в углу
        drawChipIcon(20, 14, 0xFF00FFFF); // Циан

        // 4. Нижняя панель (для кнопок)
        drawRect(0, SCREEN_HEIGHT - 40, SCREEN_WIDTH, 40, 0xFF111111);
        
        // Наши иконки на панели
        drawEyeIcon(50, SCREEN_HEIGHT - 25, 0xFFFFFF00); // Желтый
        drawArmIcon(150, SCREEN_HEIGHT - 25, 0xFFFF00FF); // Маджента

        // 5. Неоновая рамка вокруг экрана (минимализм)
        drawRect(0, 0, SCREEN_WIDTH, 2, 0xFF00FFFF); // Верх
        drawRect(0, SCREEN_HEIGHT - 2, SCREEN_WIDTH, 2, 0xFF00FFFF); // Низ
        drawRect(0, 0, 2, SCREEN_HEIGHT, 0xFF00FFFF); // Лево
        drawRect(SCREEN_WIDTH - 2, 0, 2, SCREEN_HEIGHT, 0xFF00FFFF); // Право

        sceDisplayWaitVblankStart();
    }
    return 0;
}
