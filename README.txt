TI-83 Premium CE WebApp — v1.0
====================================

Contenu du dossier :
- index.html    : Interface minimaliste TI-83 Premium CE FR (v1.0) avec menu double-clic / appui long et diagnostic intégré.
- manifest.json : Manifeste PWA pour installation autonome.
- sw.js         : Service Worker pour fonctionnement hors ligne.

Fichiers moteur à conserver à côté dans votre dépôt GitHub (root) :
- CEmu.js
- CEmu.wasm

Utilisation :
1. Déposez les fichiers de ce zip à la racine de votre dépôt GitHub (à côté de CEmu.js et CEmu.wasm).
2. Ouvrez https://bgr2709.github.io/ti83/
3. Double-cliquez ou maintenez l'écran appuyé (600 ms) pour ouvrir le menu (v1.0), charger votre fichier .rom et lire la ligne de diagnostic en vert.
