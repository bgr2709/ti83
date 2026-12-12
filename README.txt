TI-83 Premium CE WebApp — v1.3
====================================

Correction v1.3 :
- Résolution du conflit de symboles (duplicate symbol: fopen_utf8) lors de l'édition de liens WebAssembly : compilation exclusive de *.c et os/os-emscripten.c avec pont C dédié (emsc_bridge.c).
- Synchronisation directe du framebuffer RGBA8888 dans index.html (v1.3).

Mise à jour sur GitHub :
1. Remplacez .github/workflows/build.yml et index.html (ainsi que manifest.json, sw.js, VERSION.txt) sur votre dépôt bgr2709/ti83.
2. Attendez la coche verte dans l'onglet Actions (~2 min).
3. Ouvrez https://bgr2709.github.io/ti83/ et chargez votre fichier .rom.
