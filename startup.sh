#!/bin/bash

if [ ! -f "storage_vgc.img" ]; then
    echo "Error: Disk image 'storage_vgc.img' not found. Run 'initialize.sh' first."
    exit 1
fi

if [ ! -d "mount" ]; then
    echo "Creating mount directory 'mount'..."
    mkdir "mount"
fi

LOOP_DEVICE=$(sudo losetup --find --show "storage_vgc.img")
echo "Image attached to loop device: $LOOP_DEVICE"

if ! sudo blkid "$LOOP_DEVICE" > /dev/null 2>&1; then
    echo "No filesystem detected. Formatting the disk image..."
    sudo mkfs.ext4 "$LOOP_DEVICE" > /dev/null 2>&1
fi

sudo mount "$LOOP_DEVICE" "mount"
echo "Image mounted at 'mount'."

sudo ln -sf "$LOOP_DEVICE" "virtual_disk"
echo "Symbolic link 'virtual_disk' created."


