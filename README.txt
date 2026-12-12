TI-83 Premium CE WebApp — v1.6
====================================

Correction v1.6 :
- Inclusion automatique de tous les sous-dossiers C du cœur CEmu (dont `usb/*.c`) via `find . -name "*.c" ! -name "os-linux.c" ! -name "os-win32.c"` et `-Iusb`.

Mise à jour rapide :
- Vous n'avez besoin de mettre à jour que `.github/workflows/build.yml` sur GitHub pour lancer la compilation (les autres fichiers `index.html`, `manifest.json`, `sw.js`, `VERSION.txt` mettent uniquement à jour le numéro affiché en v1.6).
