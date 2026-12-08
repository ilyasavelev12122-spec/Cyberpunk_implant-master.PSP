import struct
from PIL import Image

# Загружаем твою картинку
img = Image.open('wood.png').convert('RGBA')

# Уменьшаем до 256x256 (или 128x128 для экономии памяти PSP)
img = img.resize((256, 256))

# Создаем заголовочный файл для C++
with open('texture.h', 'w') as f:
    f.write('#ifndef TEXTURE_H\n#define TEXTURE_H\n\n')
    f.write('// Размер текстуры\n')
    f.write('#define TEX_WIDTH 256\n#define TEX_HEIGHT 256\n\n')
    f.write('// Массив пикселей (ABGR для PSP)\n')
    f.write('static unsigned int wood_texture[256 * 256] = {\n')
    
    for y in range(256):
        for x in range(256):
            r, g, b, a = img.getpixel((x, y))
            
            # ВАЖНО: PSP использует формат ABGR (Alpha, Blue, Green, Red)
            # А тут мы еще немного приглушаем цвета, чтобы сделать серым
            r = int(r * 0.6) 
            g = int(g * 0.6)
            b = int(b * 0.6)
            
            # Если пиксель прозрачный, ставим 0
            if a < 128:
                color = 0x00000000
            else:
                color = 0xFF000000 | (b << 16) | (g << 8) | r # ABGR
            
            f.write(f'0x{color:08X}, ')
            if (y * 256 + x + 1) % 8 == 0:
                f.write('\n')
    
    f.write('};\n\n#endif\n')

print("Текстура сконвертирована в texture.h!")
