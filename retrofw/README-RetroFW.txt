UAE4ALL2 for RetroFW (RG300, RS-97, LDK)
========================================

Amiga emulator with OCS/ECS/AGA chipsets, 68000/68020 CPU, chip/slow/fast
memory, hard-disk folders/files and WHDLoad support.

Kickstart ROMs (not included) go in /home/retrofw/emus/uae4all2/kickstarts/
  kick12.rom  Kickstart 1.2
  kick13.rom  Kickstart 1.3   (A500)
  kick20.rom  Kickstart 2.04/2.05 (A500+ / A600)
  kick31.rom  Kickstart 3.1   (A1200)
  aros-amiga-m68k-rom.bin + aros-amiga-m68k-ext.bin  free AROS ROM (fallback)

Disk images: /home/retrofw/roms/amiga/ if it exists, otherwise
/home/retrofw/emus/uae4all2/roms/

Amiga model (main menu, left/right):
  A500        KS 1.3, OCS, 68000, 512K chip + 512K slow  (best for most games)
  A500 1MB    KS 1.3, OCS, 68000, 1MB chip
  A500 Plus   KS 2.04, ECS, 68000, 1MB chip
  A600        KS 2.05, ECS, 68000, 1MB chip
  A1200       KS 3.1, AGA, 68020, 2MB chip
  A1200 4MB   KS 3.1, AGA, 68020, 2MB chip + 4MB fast (WHDLoad)
If the model's Kickstart file is missing, a compatible one that is present
is used instead. Change memory, CPU, chipset or Kickstart by hand in
"Harddisk and Memory Options" and "More Options": the model then shows
"Custom". Settings are saved per game with the config options.

Buttons:
  D-pad     joystick / mouse      A  fire / left click
  B         2nd fire / right click X  autofire
  Y         space (configurable)   L, R  configurable
  SELECT    emulator menu          START input mode (joystick/mouse)
  SELECT+START  virtual keyboard   START in the menu: resume

Screen: the RetroFW framebuffer is 320x240, so PAL overscan beyond 240
lines is cropped and hires (640) modes are not available.
The A1200/AGA models are demanding for the 528 MHz JZ4760B: use frameskip
and expect slowdowns in heavier AGA games.
