#!/usr/bin/env python3
# maak_foto.py - Zet een foto om naar een 128x64 zwart-wit bitmap voor het OLED-schermpje.
# Gebruik:   python3 maak_foto.py afbeeldingen/extra.png
# Resultaat: src/foto.h (wordt door foto.ino gebruikt). Daarna uploaden met: pio run -t upload
# Eenmalig installeren: pip install pillow
import sys
from PIL import Image, ImageOps, ImageFilter

bron = sys.argv[1]
doel = sys.argv[2] if len(sys.argv) > 2 else "src/foto.h"

im = Image.open(bron).convert("L")      # grijswaarden

# Uitsnede van 2:1 (zoals het scherm), midden van de foto
b, h = im.size
nieuwe_h = min(h, b // 2)
nieuwe_b = nieuwe_h * 2
x0, y0 = (b - nieuwe_b) // 2, (h - nieuwe_h) // 2
im = im.crop((x0, y0, x0 + nieuwe_b, y0 + nieuwe_h))

im = im.filter(ImageFilter.UnsharpMask(radius=4, percent=180, threshold=2))  # scherper
im = ImageOps.equalize(im)                                                   # meer contrast
im = im.point(lambda v: int(255 * ((v / 255) ** 1.6)))                       # midtonen donkerder
bw = im.resize((128, 64), Image.LANCZOS).convert("1")                        # dithering

px = bw.load()
data = []
for y in range(64):
    for xb in range(16):
        byte = 0
        for i in range(8):
            if px[xb * 8 + i, y] > 0:
                byte |= 1 << i                                               # LSB eerst (XBM)
        data.append(f"0x{byte:02x}")

regels = ",\n".join("  " + ",".join(data[i:i + 16]) for i in range(0, len(data), 16))
open(doel, "w").write(f"""// foto.h - gemaakt met maak_foto.py uit: {bron}
// 128x64 zwart-wit bitmap, 1 bit per pixel.
#ifndef FOTO_H
#define FOTO_H
#include <Arduino.h>

#define FOTO_BREEDTE 128
#define FOTO_HOOGTE 64

static const unsigned char foto_bits[] PROGMEM = {{
{regels}
}};

#endif
""")
print("klaar:", doel)
