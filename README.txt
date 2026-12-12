TI-83 Premium CE WebApp — v1.1
====================================

Contenu du dossier :
- .github/workflows/build.yml : Compile automatiquement CEmu.js + CEmu.wasm sur GitHub et déploie le site.
- index.html                  : Interface minimaliste TI-83 Premium CE FR (v1.1) avec clavier corrigé.
- manifest.json               : Manifeste PWA.
- sw.js                       : Service Worker (purge automatiquement le cache v1.0).
- VERSION.txt                 : Numéro de version (v1.1).

Étapes d'installation sur GitHub :
1. Décompressez ce ZIP et placez TOUS les fichiers (y compris le dossier caché .github) à la racine de votre dépôt bgr2709/ti83.
2. Dans votre dépôt GitHub > Settings > Pages > Build and deployment > Source, sélectionnez "GitHub Actions".
3. Attendez 3 minutes que le workflow passe au vert dans l'onglet "Actions", puis ouvrez https://bgr2709.github.io/ti83/.
