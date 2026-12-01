# How to run this 
You will need:
- a FAT16/FAT32 formatted USB 
- UEFI on your PC or QEMU
- GNU-EFI, see https://wiki.osdev.org/GNU-EFI
- Your distribution's efi libraries
- If running QEMU, a copy of `OVMF_VARS.fd`

Put GNU-EFI (and `OVMF_VARS.fd` if you want to run QEMU) in the `deps/` folder.

Put your input files on your USB, then edit `main.c`, like so: 

```c
#define INPUT_FILE_PATH L"PATH\\TO\\YOUR\\FILE"
```

Then run `make`. If you are not on `x86-64`, you may need to edit the Makefile and set your architecture as well as rename your resulting `*.efi` file. See https://uefi.org/specs/UEFI/2.10/03_Boot_Manager.html#removable-media-boot-behavior for a reference for your architecture.

After this, assuming the file is named correctly, and the USB is formatted like it should be, you can move the file to `EFI/BOOT/efi-file-here` on your USB. `EFI/BOOT/` is mandatory, without these folders at the root of your USB, this won't run.

If you wish to run with QEMU, you may do so by modifying and then running the following:
```bash
sudo umount /dev/sda1 # you should check where your USB is mounted before running
sudo qemu-system-YOUR-ARCH -machine q35 -m 512M -cpu max\
  -drive if=pflash,format=raw,unit=0,file=/usr/share/OVMF/YOUR-ARCH/OVMF_CODE.fd,readonly=on \
  -drive if=pflash,format=raw,unit=1,file=./deps/OVMF_VARS.fd \
  -drive file=/dev/sda,format=raw,if=none,id=usb \ # again, make sure to check where your USB is at
  -device qemu-xhci \
  -device usb-storage,drive=usb \
  -device VGA,vgamem_mb=8 \
  -boot menu=on -net none
```

# Legal disclaimer 
I cannot be held liable if you brick your PC by running this on bare metal. Run it with QEMU if youre scared. I also cannot be held liable if you blow something up while trying to run it with QEMU.
