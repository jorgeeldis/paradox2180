#!/usr/bin/env python3
"""Paradox 2180 - generates ui/chess_pieces.c: original 2D Staunton-style chess
piece silhouettes, drawn here from simple shapes (no third-party artwork).

Each piece is drawn as a body (with detail lines cut out) on top of an
outline (the body grown by ~1.6 px, which shows through the cuts), and stored
pre-coloured as ARGB8888 for both sides, so the GPU draws it as a plain image.
"""
from PIL import Image, ImageDraw, ImageFilter
import os, sys

N   = 40          # final size in pixels
SS  = 8           # supersampling
S   = N * SS      # drawing canvas
OUT = os.path.join(os.path.dirname(__file__), '..', 'ui', 'chess_pieces.c')

def u(v): return v * SS          # design units are final pixels (0..40)

def base(d, w=26, y=34, h=4):
    """common foot: a wide plinth plus a step"""
    x0 = 20 - w / 2
    d.rounded_rectangle([u(x0), u(y), u(x0 + w), u(y + h)], radius=u(1.2), fill=255)
    d.rounded_rectangle([u(x0 + 3), u(y - 2.5), u(x0 + w - 3), u(y + 0.5)], radius=u(1), fill=255)

def pawn(d, cut):
    base(d, 22)
    d.polygon([(u(14), u(31.5)), (u(26), u(31.5)), (u(22.5), u(19)), (u(17.5), u(19))], fill=255)
    d.ellipse([u(14.5), u(17.5), u(25.5), u(21)], fill=255)          # collar
    d.ellipse([u(15), u(7.5), u(25), u(17.5)], fill=255)              # head

def rook(d, cut):
    base(d, 26)
    d.polygon([(u(12.5), u(31.5)), (u(27.5), u(31.5)), (u(25.5), u(15)), (u(14.5), u(15))], fill=255)
    d.rectangle([u(11.5), u(11), u(28.5), u(15.5)], fill=255)          # top ring
    for x in (11.5, 18, 24.5):                                         # battlements
        d.rectangle([u(x), u(6.5), u(x + 4), u(11.5)], fill=255)
    cut.line([(u(13.5), u(15.5)), (u(26.5), u(15.5))], fill=255, width=int(u(1.1)))
    cut.line([(u(13), u(29)), (u(27), u(29))], fill=255, width=int(u(1.1)))

def knight(d, cut):
    base(d, 26)
    body = [(13, 31.5), (28, 31.5), (28.5, 24), (27.5, 16), (25, 10.5), (21, 7.5),
            (19.5, 5), (17.5, 7.5), (14, 9.5), (11, 14), (9, 18.5), (9.5, 21.5),
            (12, 22.5), (15, 20.5), (18.5, 19), (16, 24.5)]
    d.polygon([(u(x), u(y)) for x, y in body], fill=255)
    cut.ellipse([u(16.3), u(11.3), u(18.7), u(13.5)], fill=255)        # eye
    cut.line([(u(22), u(9.5)), (u(26.5), u(15)), (u(27.3), u(22))], fill=255, width=int(u(1.1)))   # mane
    cut.line([(u(9.8), u(19.5)), (u(12), u(19.6))], fill=255, width=int(u(0.9)))                    # nostril

def bishop(d, cut):
    base(d, 24)
    d.polygon([(u(14), u(31.5)), (u(26), u(31.5)), (u(23), u(21)), (u(17), u(21))], fill=255)
    d.ellipse([u(14), u(19.5), u(26), u(23)], fill=255)                # collar
    d.ellipse([u(14.5), u(8.5), u(25.5), u(21.5)], fill=255)           # mitre
    d.polygon([(u(16), u(11.5)), (u(24), u(11.5)), (u(20), u(5.5))], fill=255)
    d.ellipse([u(18.3), u(3), u(21.7), u(6.4)], fill=255)              # top ball
    cut.line([(u(22.5), u(10.5)), (u(18.5), u(15.5))], fill=255, width=int(u(1.2)))   # slit
    cut.line([(u(14.5), u(21.2)), (u(25.5), u(21.2))], fill=255, width=int(u(0.9)))

def queen(d, cut):
    base(d, 26)
    d.polygon([(u(13), u(31.5)), (u(27), u(31.5)), (u(24), u(20)), (u(16), u(20))], fill=255)
    d.ellipse([u(13.5), u(18.5), u(26.5), u(22)], fill=255)
    pts = [(10.5, 9.5), (14.5, 18), (15.5, 7.5), (18.5, 17), (20, 6), (21.5, 17),
           (24.5, 7.5), (25.5, 18), (29.5, 9.5), (27, 19.5), (13, 19.5)]
    d.polygon([(u(x), u(y)) for x, y in pts], fill=255)                # crown points
    for x, y in ((10.5, 9.5), (15.5, 7.5), (20, 6), (24.5, 7.5), (29.5, 9.5)):
        d.ellipse([u(x - 1.7), u(y - 1.7), u(x + 1.7), u(y + 1.7)], fill=255)
    cut.line([(u(13.8), u(20.2)), (u(26.2), u(20.2))], fill=255, width=int(u(0.9)))

def king(d, cut):
    base(d, 26)
    d.polygon([(u(13), u(31.5)), (u(27), u(31.5)), (u(24), u(20)), (u(16), u(20))], fill=255)
    d.ellipse([u(13.5), u(18.5), u(26.5), u(22)], fill=255)
    d.chord([u(11), u(9), u(29), u(27)], 180, 360, fill=255)           # crown dome
    d.rectangle([u(12.5), u(16.5), u(27.5), u(20)], fill=255)
    d.rectangle([u(18.8), u(2), u(21.2), u(10)], fill=255)             # cross
    d.rectangle([u(16.5), u(4.2), u(23.5), u(6.6)], fill=255)
    cut.line([(u(13.8), u(20.2)), (u(26.2), u(20.2))], fill=255, width=int(u(0.9)))
    cut.line([(u(20), u(11)), (u(20), u(17.5))], fill=255, width=int(u(0.9)))

PIECES = [('pawn', pawn), ('knight', knight), ('bishop', bishop),
          ('rook', rook), ('queen', queen), ('king', king)]

def render(fn):
    sil = Image.new('L', (S, S), 0); cut = Image.new('L', (S, S), 0)
    fn(ImageDraw.Draw(sil), ImageDraw.Draw(cut))
    fill = Image.composite(Image.new('L', (S, S), 0), sil, cut)        # body minus detail lines
    outline = sil.filter(ImageFilter.MaxFilter(2 * int(1.6 * SS) + 1)) # grow ~1.6 px
    down = lambda im: im.resize((N, N), Image.LANCZOS)
    return down(fill), down(outline)

SIDES = {  # name: (fill, outline) - same colours the board used for its discs
    'w': ((0xE8, 0xEE, 0xF6), (0x0B, 0x11, 0x18)),
    'b': ((0x05, 0x08, 0x0C), (0x5C, 0xF0, 0x8A)),
}

def compose(fill, outline, fc, oc):
    img = Image.new('RGBA', (N, N), (0, 0, 0, 0))
    lay = Image.new('RGBA', (N, N), oc + (255,)); lay.putalpha(outline)
    img = Image.alpha_composite(img, lay)
    lay = Image.new('RGBA', (N, N), fc + (255,)); lay.putalpha(fill)
    return Image.alpha_composite(img, lay)

def c_array(name, im):
    r, g, b, a = im.split()
    im = Image.merge('RGBA', (b, g, r, a))          # LVGL ARGB8888 is B,G,R,A in memory
    px = list(im.tobytes())
    rows = [', '.join('0x%02X' % v for v in px[i:i + 16]) for i in range(0, len(px), 16)]
    return 'LV_ATTRIBUTE_MEM_ALIGN static const uint8_t %s[%d] = {\n    %s\n};\n' % (name, len(px), ',\n    '.join(rows))

def main():
    out = ['/* Paradox 2180 - chess pieces, %dx%d ARGB8888. GENERATED by tools/gen_pieces.py' % (N, N),
           ' * from original artwork drawn in that script. Do not edit. */',
           '#include "chess_pieces.h"', '']
    preview = Image.new('RGBA', (N * 12 + 20, N + 20), (34, 49, 66, 255))
    names = []
    for i, (name, fn) in enumerate(PIECES):
        f, o = render(fn)
        for j, (side, (fc, oc)) in enumerate(SIDES.items()):
            img = compose(f, o, fc, oc)
            out.append(c_array('%s_%s' % (side, name), img))
            names.append('%s_%s' % (side, name))
            preview.alpha_composite(img, (10 + (j * 6 + i) * N, 10))
    out.append('#define DSC(n) { .header = { .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_ARGB8888, \\')
    out.append('                   .w = CHESS_PIECE_PX, .h = CHESS_PIECE_PX, .stride = CHESS_PIECE_PX * 4 }, \\')
    out.append('                   .data_size = sizeof n, .data = n }')
    for side in SIDES:
        out.append('const lv_image_dsc_t chess_piece_%s[7] = { ' % side +
                   ', '.join('[%d] = DSC(%s_%s)' % (k + 1, side, n) for k, (n, _) in enumerate(PIECES)) + ' };')
    open(OUT, 'w').write('\n'.join(out) + '\n')
    if len(sys.argv) > 1: preview.resize((preview.width * 3, preview.height * 3), Image.NEAREST).save(sys.argv[1])
    print('wrote', os.path.normpath(OUT))

main()
