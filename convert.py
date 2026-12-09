import os
from PIL import Image

with open('textures.h', 'w') as f:
    f.write('#ifndef TEXTURES_H\n#define TEXTURES_H\n\n')
    
    # Имена файлов, которые лежат прямо в корне репозитория
    files = ['Background.png', 'metal-table.png', 'chip.png']
    
    for filename in files:
        # Ищем файл прямо в текущей папке
        if not os.path.exists(filename):
            print(f"ОШИБКА: Файл {filename} не найден в корне! Проверь название.")
            exit(1) 
            
        print(f"Успешно найдено: {filename}")
        
        # Имя переменной для C++ (metal-table -> metal_table, chip -> chip)
        name = filename.replace('.png', '').lower().replace('-', '_')
        img = Image.open(filename).convert('RGBA')
        
        # 1. ПЕРЕКРАСКА ЧИПА В СИНИЙ (стекло)
        if name == 'chip':
            print(" -> Перекрашиваю чип в синий...")
            pixels = img.load()
            for y in range(img.height):
                for x in range(img.width):
                    r, g, b, a = pixels[x, y]
                    if a > 0: 
                        pixels[x, y] = (r // 4, g // 2, min(b + 150, 255), a)

        # 2. ЗАТЕМНЕНИЕ СТОЛА
        if name == 'metal_table':
            print(" -> Затемняю стол...")
            pixels = img.load()
            for y in range(img.height):
                for x in range(img.width):
                    r, g, b, a = pixels[x, y]
                    pixels[x, y] = (int(r*0.5), int(g*0.5), int(b*0.5), a)

        # 3. МАСШТАБИРОВАНИЕ (защита памяти PSP)
        if img.width > 256 or img.height > 256:
            print(f" -> Уменьшаю до 256x256...")
            img.thumbnail((256, 256))
            
        w, h = img.size
        f.write(f'#define {name.upper()}_W {w}\n')
        f.write(f'#define {name.upper()}_H {h}\n')
        f.write(f'static unsigned int {name}_data[{w * h}] = {{\n')
        
        for y in range(h):
            for x in range(w):
                r, g, b, a = img.getpixel((x, y))
                if a < 128:
                    color = 0x00000000
                else:
                    color = 0xFF000000 | (b << 16) | (g << 8) | r # Формат ABGR для PSP
                f.write(f'0x{color:08X},')
            f.write('\n')
        f.write('};\n\n')

    f.write('#endif\n')
print("УСПЕХ! Текстуры скомпилированы в textures.h")
