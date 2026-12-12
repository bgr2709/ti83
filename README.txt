TI-83 Premium CE WebApp — v1.7
====================================

Corrections v1.7 (affichage LCD) :
1. Export de `HEAPU8` dans `EXPORTED_RUNTIME_METHODS` (sans lui, `Module.HEAPU8` était undefined et le canvas n'était jamais mis à jour).
2. Exécution de `emu_run(800000ULL)` par frame à 60 Hz (48 MHz, cadence réelle du processeur eZ80, au lieu de `emu_run(1)` qui faisait 60 cycles/s).
3. Conversion RGBA + canal alpha forcé à `0xFF` sur le framebuffer LCD et appui automatique sur `ON` (`row=2, col=0`) au démarrage.
