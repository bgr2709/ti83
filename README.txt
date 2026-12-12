TI-83 Premium CE WebApp — v1.5
====================================

Correction v1.5 :
- Ajout de l'en-tête manquant `#include "keypad.h"` dans `emsc_bridge.c` pour déclarer `emu_keypad_event`.

Mise à jour sur GitHub :
1. Remplacez `.github/workflows/build.yml` et les fichiers racine (`index.html`, `manifest.json`, `sw.js`, `VERSION.txt`) sur votre dépôt `bgr2709/ti83`.
2. Attendez la coche verte dans l'onglet Actions (~1-2 min).
3. Ouvrez `https://bgr2709.github.io/ti83/` et chargez votre fichier `.rom`.
