#!/bin/zsh

# cd jpg_landscape
cd jpg320

for h in {00..23}; do
  mkdir -p ../bmp/${h}
  for m in {00..59}; do
    # find ${h}/${m}/*.jpg -exec sh -c 'echo "resize $1"; magick "$1" -resize 480x320^ -gravity Center -extent 480x320 -alpha off -compress none -define bmp:subtype=RGB565 "../bmp/${2}/${3}.bmp"' _ {} ${h} ${m} \;
    find ${h}/${m}/*.jpg -exec sh -c 'echo "resize $1"; magick "$1" -resize 240x320^ -gravity Center -extent 240x320 -alpha off -compress none -define bmp:subtype=RGB565 "../bmp/${2}/${3}.bmp"' _ {} ${h} ${m} \;
  done
done
cd ..
