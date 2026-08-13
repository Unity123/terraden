#!/usr/bin/bash

for dir in _TEX*; do cd $dir; echo "y" | python3 ../imagefinagler.py; mv NAME.TXR ../${dir:1}.TXR; cd ../; done
for dir in _SPR*; do cd $dir; echo "n" | python3 ../imagefinagler.py; mv NAME.TXR ../${dir:1}.TXR; cd ../; done