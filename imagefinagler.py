#!/usr/bin/python3
from PIL import Image, ImageColor
import glob
import os
import sys
import dithering

resize = False

if input("Resize images to 32x32? (y/n, for textures, not good for sprites) ") == "y":
	resize = True

def rle(b):
	b2 = bytearray()
	count = 0
	last = -999
	for by in b:
		if by != last or count >= 255:
			if count > 0:
				b2.append(count)
				b2.append(last)
			last = by
			count = 1
		else:
			count = count + 1
	return b2

_p = open("../palette.hex", "r")

pal = []
pal2 = []

for color in _p:
	pal.extend(ImageColor.getrgb("#" + color.strip()))
	pal2.append("#" + color.strip())

_p.close()

pimg = Image.new("P", (1, 1))
pimg.putpalette(pal)

files = glob.glob(glob.escape(os.getcwd()) + "/*.png")

outp = bytearray()

outp.append(len(files))

files.sort()

for filename in files:
	im = Image.open(filename)
	im = im.transpose(Image.TRANSPOSE)
	if resize:
		im = im.resize((32, 32))
	im = dithering.dither(im, "bayer8x8", palette=pal2)
	newi = im.quantize(palette=pimg, dither=Image.Dither.NONE)
	by = newi.tobytes()
	by = rle(by)
	outp.extend(len(by).to_bytes(2, "little"))
	width, height = newi.size
	outp.extend(width.to_bytes(2, "little"))
	outp.extend(height.to_bytes(2, "little"))
	outp.extend(by)

f = open("NAME.TXR", "wb")

f.write(outp)

f.close()