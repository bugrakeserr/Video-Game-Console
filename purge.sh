#!/bin/bash


# Run terminate script to unmount and detach
./terminate.sh

# Remove the image file
if [ -f "storage_vgc.img" ]; then
    echo "Removing disk image 'storage_vgc.img'..."
    sudo rm -f "storage_vgc.img"
    echo "Disk image 'storage_vgc.img' deleted."
 
else
    echo "No disk image found to delete."
fi
