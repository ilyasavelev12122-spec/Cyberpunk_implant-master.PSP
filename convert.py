from PIL import Image

# Загружаем картинку
img = Image.open('wood.png').convert('RGBA')
img = img.resize((256, 256)) # Уменьшаем для PSP

with open('texture.h', 'w') as f:
    f.write('#ifndef TEXTURE_H\n#define TEXTURE_H\n\n')
    f.write('#define TEX_WIDTH 256\n#define TEX_HEIGHT 256\n\n')
    f.write('static unsigned int wood_texture[256 * 256] = {\n')
    
    for y in range(256):
        for x in range(256):
            r, g, b, a = img.getpixel((x, y))
            
            # Делаем картинку серой (умножаем на 0.6 для затемнения)
            r = int(r * 0.6) 
            g = int(g * 0.6)
            b = int(b * 0.6)
            
            if a < 128:
                color = 0x00000000
            else:
                # Формат ABGR для PSP (Alpha, Blue, Green, Red)
                color = 0xFF000000 | (b << 16) | (g << 8) | r 
            
            f.write(f'0x{color:08X}, ')
            if (y * 256 + x + 1) % 8 == 0:
                f.write('\n')
    
    f.write('};\n\n#endif\n')

print("Успех! texture.h создан.")
