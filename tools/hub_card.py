#!/usr/bin/env python3
"""Renders the card picture for The Firmware Hub (fmhub.json's "image"): every instrument's screen in a
5 x 4 grid, the last two cells the name.

    python3 tools/hub_card.py      # builds build/h1host first, writes docs/img/hub-card.webp

Each tile is the host renderer's 240 x 240 frame, taken mid-phrase while a short tune plays, so the
pictures are the real firmware, scaled to fit. The Hub wants a square of 240 to 1024 px, 300 KB at most,
as PNG, WebP or JPEG. Needs Pillow; the name is set in fm1-base's Barlow.
"""
import os
import subprocess
import sys
import tempfile

from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import guide_media as g  # noqa: E402

OUT = os.path.join(g.ROOT, "docs", "img", "hub-card.webp")
FONT = os.path.join(g.ROOT, "base", "assets", "fonts", "BarlowSemiCondensed-Bold.ttf")
ACCENT = (0xFF, 0x46, 0x28)  # fmhub.json "color" (GABBA's ink)
SIZE, COLS, ROWS, MARGIN, GAP = 1024, 5, 4, 12, 8
TILE = (SIZE - 2 * MARGIN - (COLS - 1) * GAP) // COLS
# pictures that read better later in the phrase, once their trails have built up
LATE = {"ORBIT", "INK"}


def shot(tmp, i, name):
    at = 2950 if name in LATE else 1100
    words, t = ["inst", str(i), "run", "2000"], 0
    for tt, k, d in sorted(g.PHRASE):
        if tt > at:
            break
        words += ["run", str(tt - t), "key", str(k), str(d)]
        t = tt
    words += ["run", str(at - t + 50 if name in LATE else 120), "shot", name.lower()]
    g.run(tmp, words)
    return Image.open(os.path.join(tmp, name.lower() + ".ppm")).convert("RGB").resize((TILE, TILE), Image.LANCZOS)


def cell(i):
    return MARGIN + (i % COLS) * (TILE + GAP), MARGIN + (i // COLS) * (TILE + GAP)


def main():
    subprocess.run([os.path.join(g.ROOT, "tools", "build_host.sh")], check=True, stdout=subprocess.DEVNULL)
    names = g.instruments()[:COLS * ROWS - 2]
    height = MARGIN * 2 + ROWS * TILE + (ROWS - 1) * GAP
    card = Image.new("RGB", (SIZE, SIZE), (0, 0, 0))
    top = (SIZE - height) // 2
    with tempfile.TemporaryDirectory() as tmp:
        for i, name in enumerate(names):
            x, y = cell(i)
            card.paste(shot(tmp, i, name), (x, y + top))
    # the name, in the cells left over
    x, y = cell(len(names))
    w = (COLS * ROWS - len(names)) * (TILE + GAP) - GAP
    draw = ImageDraw.Draw(card)
    big, small = ImageFont.truetype(FONT, 120), ImageFont.truetype(FONT, 40)
    l, t, r, b = draw.textbbox((0, 0), "h1", font=big)
    l2, t2, r2, b2 = draw.textbbox((0, 0), "SMK-37 ELITE", font=small)
    total = (b - t) + 14 + (b2 - t2)
    y0 = y + top + (TILE - total) / 2
    draw.text((x + (w - (r - l)) / 2 - l, y0 - t), "h1", font=big, fill=ACCENT)
    draw.text((x + (w - (r2 - l2)) / 2 - l2, y0 + (b - t) + 14 - t2), "SMK-37 ELITE", font=small, fill=ACCENT)
    card.save(OUT, lossless=True, quality=100, method=6)
    if os.path.getsize(OUT) > 300 * 1024:      # (the Hub's limit: lossy, then)
        card.save(OUT, quality=88, method=6)
    print("wrote", OUT, os.path.getsize(OUT), "bytes:", ", ".join(names))


if __name__ == "__main__":
    main()
