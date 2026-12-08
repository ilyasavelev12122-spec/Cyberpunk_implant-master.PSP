#include <pspkernel.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("BlackScreenFix", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main() {
    // Включаем экран и ждем
    sceDisplaySetFrameBuf((void*)0x44000000, 512, PSP_DISPLAY_PIXEL_FORMAT_8888, 1);
    sceDisplayWaitVblankStart();
    
    // Указатель на видеопамять
    unsigned int *vram = (unsigned int*)0x44000000;

    while (1) {
        // Просто забиваем экран КРАСНЫМ цветом (ABGR)
        for (int i = 0; i < 512 * 272; i++) {
            vram[i] = 0xFF0000FF; // Красный
        }
        
        // Ждем вертикальную синхронизацию
        sceDisplayWaitVblankStart();
    }
    
    return 0;
}
