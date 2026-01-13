#!/bin/bash

MOUNT_DIR="mount"
SYMLINK="virtual_disk"

if mountpoint -q "mount"; then
    echo "Unmounting 'mount'..."
    sudo umount "mount"
    sudo rm -rf "mount"
else
    echo "Mount point 'mount' is not mounted."
fi

if [ -L "virtual_disk" ]; then
    LOOP_DEVICE=$(readlink "virtual_disk")
    echo "Detaching loop device: $LOOP_DEVICE..."
    sudo losetup -d "$LOOP_DEVICE"
    sudo rm -f "virtual_disk"
    echo "Symbolic link 'virtual_disk' removed."
else
    echo "No symbolic link found to detach."
fi

