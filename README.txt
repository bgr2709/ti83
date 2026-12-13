TI-83 Premium CE WebApp — v2.0
==============================

Correctifs (écran noir + clavier)
---------------------------------
1. bridge/emsc_bridge.c remplace os/os-emscripten.c (qui définit déjà main()) :
   plus de conflit de symboles, callbacks gui_* fournis, journal CEmu lisible par le JS.
2. Conversion des pixels : panel.display est en 0xFFRRGGBB (octets B,G,R,A en mémoire),
   un ImageData veut R,G,B,A -> permutation R/B dans emsc_get_frame().
3. La boucle d'émulation est pilotée par le JS (requestAnimationFrame, rattrapage du
   temps réel, plafonné) : CLOCK_RUN vaut 60 Hz, donc emu_run(1) = 1/60 s émulée.
4. Accès au tas WASM robuste (HEAPU8 / wasmMemory), affichage sans copie intermédiaire.
5. Compilation avec -DNDEBUG (un assert() du coeur ne tue plus l'émulation),
   pile de 1 Mo, mémoire initiale 64 Mo.
6. Matrice clavier corrigée : les rangées 1 et 6 étaient inversées
   (f(x), fenêtre, zoom, trace, graphe, ÷ × − + et entrer). Vérifiée contre
   gui/sdl/keymap.c de CEmu.
7. Le menu (double-clic / appui long / Échap) affiche un diagnostic en direct :
   PC, état on/off, registres LCD/panneau, nombre de pixels allumés, derniers
   messages de CEmu et erreurs éventuelles.
8. sw.js : réseau d'abord (plus de vieux CEmu.wasm servi depuis le cache).

Déploiement
-----------
Pousser sur la branche main : le workflow compile CEmu.js / CEmu.wasm et déploie
sur GitHub Pages. Les fichiers CEmu.js / CEmu.wasm ne sont PAS dans le dépôt.
Après déploiement, recharger sans cache (Ctrl+Maj+R) ou vider les données du site.
