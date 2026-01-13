#!/bin/bash

echo "Initializing the virtual disk..."
if [ -f "storage_vgc.img" ]; then
    echo "Previous image found. Overwriting..."
    sudo rm -f "storage_vgc.img"
fi

dd if=/dev/zero of="storage_vgc.img" bs=1M count=100
echo "Disk image 'storage_vgc.img' created successfully."
