TI-83 Premium CE WebApp — v1.2
====================================

Correction v1.2 :
- Résolution du chemin Emscripten dans .github/workflows/build.yml (core/emscripten + fallback compilation directe du cœur CEmu).
- Mise à jour de index.html (v1.2) avec boucle de rendu LCD et diagnostic intégré.

Mise à jour sur GitHub :
1. Remplacez .github/workflows/build.yml et index.html (ainsi que manifest.json, sw.js, VERSION.txt) sur votre dépôt bgr2709/ti83.
2. Attendez la coche verte dans l'onglet Actions (~3 min).
3. Ouvrez https://bgr2709.github.io/ti83/ et chargez votre fichier .rom.
