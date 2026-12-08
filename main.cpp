#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>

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

// Рисуем текст (упрощенно, палочками, только для нужных слов)
// 0 - пусто, 1 - пиксель
void drawText(const char* text, int x, int y, unsigned int color) {
    // Очень простой вывод, просто чтобы видеть слова
    // В реальной игре тут нужен нормальный шрифт
    int cx = x;
    while (*text) {
        drawRect(cx, y, 4, 6, color); // Заглушка вместо буквы
        cx += 6;
        text++;
    }
}

int main() {
    sceDisplaySetFrameBuf(vram, BUF_WIDTH, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    
    // Состояние игры
    int state = 0; // 0 = Взять, 1 = Установить, 2 = Прошить, 3 = Мини-игра
    int cursorPos = 0; // 0 = левый слот, 1 = правый слот
    int hasPart = 0;   // Взяли ли деталь
    int partInstalled = 0; // Установлена ли
    int miniGameIndex = 0; // Текущий шаг в мини-игре
    int miniGameTimer = 0;
    
    // Кнопки для мини-игры (0 = Крест, 1 = Круг, 2 = Квадрат, 3 = Треугольник)
    int combo[4] = {0, 1, 2, 3}; 
    
    int prevButtons = 0;

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        
        // Логика навигации (Стик влево/вправо)
        if (pad.Lx < 100 && cursorPos > 0) cursorPos = 0;
        if (pad.Lx > 150 && cursorPos < 1) cursorPos = 1;

        // Логика нажатий
        if (state == 0) {
            // Берем деталь
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorPos == 0) { hasPart = 1; state = 1; } // Взяли
            }
        } else if (state == 1) {
            // Устанавливаем деталь
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (cursorPos == 1 && hasPart) { partInstalled = 1; state = 2; }
            }
        } else if (state == 2) {
            // Переход к прошивке (наводим на центр и жмем треугольник)
            if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) {
                if (partInstalled) { state = 3; miniGameIndex = 0; }
            }
        } else if (state == 3) {
            // Мини-игра (танцы)
            miniGameTimer++;
            if (miniGameTimer > 60) { // Если не успел за секунду - проиграл (сброс)
                miniGameTimer = 0;
                miniGameIndex = 0;
            }
            
            // Проверяем нажатия
            if ((pad.Buttons & PSP_CTRL_CROSS) && !(prevButtons & PSP_CTRL_CROSS)) {
                if (combo[miniGameIndex] == 0) { miniGameIndex++; miniGameTimer = 0; }
                else { miniGameIndex = 0; } // Ошибка
            }
            if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(prevButtons & PSP_CTRL_CIRCLE)) {
                if (combo[miniGameIndex] == 1) { miniGameIndex++; miniGameTimer = 0; }
                else { miniGameIndex = 0; }
            }
            if ((pad.Buttons & PSP_CTRL_SQUARE) && !(prevButtons & PSP_CTRL_SQUARE)) {
                if (combo[miniGameIndex] == 2) { miniGameIndex++; miniGameTimer = 0; }
                else { miniGameIndex = 0; }
            }
            if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(prevButtons & PSP_CTRL_TRIANGLE)) {
                if (combo[miniGameIndex] == 3) { miniGameIndex++; miniGameTimer = 0; }
                else { miniGameIndex = 0; }
            }
            
            // Если прошли все 4 шага
            if (miniGameIndex >= 4) {
                state = 0; // Возвращаемся в начало (успех!)
                hasPart = 0;
                partInstalled = 0;
            }
        }

        prevButtons = pad.Buttons;

        // --- РЕНДЕР ---
        // 1. Очистка (тёмный фон)
        drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0xFF1A1A1A);

        // 2. Интерфейс
        if (state == 0) {
            // "Возьми деталь" (Квадрат в левом слоте)
            drawRect(100, 100, 50, 50, 0xFF333333); // Пустой слот
            if (cursorPos == 0) drawRect(95, 95, 60, 60, 0xFF00FFFF); // Неоновая рамка
            drawText("ВОЗЬМИ ДЕТАЛЬ (КВАДРАТ)", 100, 60, 0xFFFFFFFF);
        } 
        else if (state == 1) {
            // "Установи деталь" (в правом слоте)
            drawRect(300, 100, 50, 50, 0xFF333333); // Пустой слот
            if (cursorPos == 1) drawRect(295, 95, 60, 60, 0xFF00FFFF);
            drawText("УСТАНОВИ (КВАДРАТ)", 300, 60, 0xFFFFFFFF);
            if (hasPart) drawRect(100, 100, 50, 50, 0xFFFFFF00); // Деталь в руках
        }
        else if (state == 2) {
            // "Прошей" (Треугольник)
            drawRect(SCREEN_WIDTH/2 - 30, SCREEN_HEIGHT/2 - 30, 60, 60, 0xFF00FF00);
            drawText("ПРОШИТЬ (ТРЕУГОЛЬНИК)", SCREEN_WIDTH/2 - 60, SCREEN_HEIGHT/2 - 60, 0xFFFFFFFF);
        }
        else if (state == 3) {
            // Мини-игра
            drawText("ПРОШИВКА: ЖМИ ПОСЛЕДОВАТЕЛЬНО", SCREEN_WIDTH/2 - 100, 50, 0xFFFFFF00);
            
            // Рисуем подсказки (какая кнопка нужна)
            for (int i = 0; i < 4; i++) {
                if (i < miniGameIndex) {
                    drawRect(150 + i * 40, 100, 30, 30, 0xFF555555); // Пройдено
                } else if (i == miniGameIndex) {
                    // Текущая кнопка (мигает)
                    unsigned int c = (miniGameTimer % 20 < 10) ? 0xFF00FFFF : 0xFF0000FF;
                    drawRect(150 + i * 40, 100, 30, 30, c); 
                } else {
                    drawRect(150 + i * 40, 100, 30, 30, 0xFF333333); // Будущее
                }
            }
        }

        sceDisplayWaitVblankStart();
    }
    return 0;
}
