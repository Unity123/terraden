#!/usr/bin/bash

WATCOM=/opt/watcom
LDEV=$(losetup -f)

rm TERRA.IMG
dd if=/dev/zero of=TERRA.IMG bs=1k count=1440
losetup $LDEV TERRA.IMG
mkfs.fat -F 12 $LDEV
losetup -d $LDEV

mkdir /media/TERRA
mount TERRA.IMG /media/TERRA
cp TERRA.exe *.TXR /media/TERRA
cp $WATCOM/binw/dos4gw.exe /media/TERRA
umount /media/TERRA
rmdir /media/TERRA