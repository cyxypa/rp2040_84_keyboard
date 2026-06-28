from pathlib import Path
from PIL import Image, ImageSequence

PROJECT = Path(__file__).resolve().parents[1]
ASSET_DIR = PROJECT / "assets"
SRC_DIR = PROJECT / "src"
W, H = 32, 128
FRAME_BYTES = W * (H // 8)

ASSETS = [
    ("start", "start.gif"),
    ("fn_lock", "fn_lock.gif"),
    ("tell_me", "tell_me.gif"),
    ("caps_lock", "caps_lock.png"),
]


def frame_to_bytes(frame: Image.Image) -> bytes:
    im = frame.convert("RGBA")
    if im.size != (W, H):
        im = im.resize((W, H), Image.Resampling.NEAREST)

    buf = bytearray(FRAME_BYTES)
    for y in range(H):
        for x in range(W):
            r, g, b, a = im.getpixel((x, y))
            lum = (r * 299 + g * 587 + b * 114) // 1000
            if a > 127 and lum > 127:
                buf[(y // 8) * W + x] |= 1 << (y & 7)
    return bytes(buf)


def load_frames(filename: str):
    im = Image.open(ASSET_DIR / filename)
    frames = []
    durations = []
    for fr in ImageSequence.Iterator(im):
        frames.append(frame_to_bytes(fr))
        durations.append(fr.info.get("duration", im.info.get("duration", 100)) or 100)
    return frames, durations


def c_bytes(buf: bytes, indent: str) -> str:
    return ",\n".join(
        indent + ", ".join(f"0x{b:02X}u" for b in buf[i : i + 16])
        for i in range(0, len(buf), 16)
    )


def main():
    data = {name: (*load_frames(filename), filename) for name, filename in ASSETS}

    c = []
    c.append('#include "oled_assets.h"\n')
    c.append("#include <stdint.h>\n")
    c.append("// Auto-generated. Do not edit by hand.\n")
    c.append("// Frame format: 32x128 logical OLED bitmap, SSD1306 page order, bit0 at top.\n\n")

    for name, (frames, durations, filename) in data.items():
        if name == "caps_lock":
            c.append(f"const uint8_t oled_{name}_frame[OLED_FRAME_BYTES] = {{\n")
            c.append(c_bytes(frames[0], "    "))
            c.append("\n};\n\n")
        else:
            macro = f"OLED_{name.upper()}_FRAME_COUNT"
            c.append(f"const uint8_t oled_{name}_frames[{macro}][OLED_FRAME_BYTES] = {{\n")
            for idx, buf in enumerate(frames):
                c.append(f"    {{ // frame {idx}\n")
                c.append(c_bytes(buf, "        "))
                c.append("\n    }")
                if idx != len(frames) - 1:
                    c.append(",")
                c.append("\n")
            c.append("};\n\n")
            c.append(f"const uint16_t oled_{name}_frame_ms[{macro}] = {{\n    ")
            c.append(", ".join(f"{int(ms)}u" for ms in durations))
            c.append("\n};\n\n")

    h = f'''#ifndef OLED_ASSETS_H
#define OLED_ASSETS_H

#include <stdint.h>
#include "oled.h"

#define OLED_START_FRAME_COUNT {len(data["start"][0])}u
#define OLED_FN_LOCK_FRAME_COUNT {len(data["fn_lock"][0])}u
#define OLED_TELL_ME_FRAME_COUNT {len(data["tell_me"][0])}u

extern const uint8_t oled_start_frames[OLED_START_FRAME_COUNT][OLED_FRAME_BYTES];
extern const uint16_t oled_start_frame_ms[OLED_START_FRAME_COUNT];

extern const uint8_t oled_fn_lock_frames[OLED_FN_LOCK_FRAME_COUNT][OLED_FRAME_BYTES];
extern const uint16_t oled_fn_lock_frame_ms[OLED_FN_LOCK_FRAME_COUNT];

extern const uint8_t oled_tell_me_frames[OLED_TELL_ME_FRAME_COUNT][OLED_FRAME_BYTES];
extern const uint16_t oled_tell_me_frame_ms[OLED_TELL_ME_FRAME_COUNT];

extern const uint8_t oled_caps_lock_frame[OLED_FRAME_BYTES];

#endif
'''

    (SRC_DIR / "oled_assets.c").write_text("".join(c), encoding="utf-8")
    (SRC_DIR / "oled_assets.h").write_text(h, encoding="utf-8")


if __name__ == "__main__":
    main()
