import os
from PIL import Image

os.makedirs('assets', exist_ok=True)

with open('textures.h', 'w') as f:
    f.write('#ifndef TEXTURES_H\n#define TEXTURES_H\n\n')
    
    # ТОЧНЫЕ ИМЕНА ТВОИХ ФАЙЛОВ
    files = ['Background.png', 'Metal-table.png', 'Chip.png']
    
    for filename in files:
        if not os.path.exists(f'assets/{filename}'):
            print(f"ОШИБКА: {filename} не найден в папке assets!")
            continue
            
        # Имя переменной для C++ (background, metal-table -> metal_table, chip)
        name = filename.replace('.png', '').lower().replace('-', '_')
        img = Image.open(f'assets/{filename}').convert('RGBA')
        
        # МАГИЯ ПЕРЕКРАСКИ
        if name == 'chip':
            pixels = img.load()
            for y in range(img.height):
                for x in range(img.width):
                    r, g, b, a = pixels[x, y]
                    if a > 0: 
                        # Делаем из зеленого синее стекло
                        pixels[x, y] = (r // 4, g // 2, min(b + 100, 255), a)
                        
        if name == 'metal_table':
            pixels = img.load()
            for y in range(img.height):
                for x in range(img.width):
                    r, g, b, a = pixels[x, y]
                    # Затемняем стол, чтобы фон выделялся
                    pixels[x, y] = (int(r*0.6), int(g*0.6), int(b*0.6), a)

        # Масштабируем (чтобы не сожрало память PSP)
        if img.width > 256 or img.height > 256:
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
                    color = 0xFF000000 | (b << 16) | (g << 8) | r # ABGR
                f.write(f'0x{color:08X},')
            f.write('\n')
        f.write('};\n\n')

    f.write('#endif\n')
print("Текстуры готовы!")
