TI-83 Premium CE WebApp — v1.9
====================================

Corrections alignées exactement sur os-emscripten.c de CEmu :
1. Activation du DMA et du gamma LCD (`emu_set_lcd_dma(1); emu_set_lcd_gamma(1);`) juste après `emu_load()` — sans ces deux appels, le framebuffer `panel.display` reste noir.
2. Cadence de boucle officielle `emu_run(1u)` dans `main_loop_tick()` (identique à `emu_loop()` de `os-emscripten.c`).
3. Lecture directe du framebuffer officiel `&(panel.display[0][0])` défini dans `panel.h`.
