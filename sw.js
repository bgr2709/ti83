// Cache hors ligne TI-83 Premium CE.
// Incrémenter CACHE_NAME à chaque modification des ressources distribuées.
const CACHE_NAME = 'ti83-ce-v5.0-state-1';
const APP_SHELL = [
  './',
  './index.html',
  './CEmu.js',
  './CEmu.wasm',
  './icon-white-180.png',
  './apple-touch-icon.png',
  './icon-white-512.png'
];

self.addEventListener('install', event => {
  event.waitUntil((async () => {
    const cache = await caches.open(CACHE_NAME);
    // Ces ressources sont toutes produites/publiées par le workflow GitHub Actions.
    // L'installation échoue si le moteur JS ou WASM manque : on évite un faux mode hors ligne.
    await cache.addAll(APP_SHELL);
    await self.skipWaiting();
  })());
});

self.addEventListener('activate', event => {
  event.waitUntil((async () => {
    const keys = await caches.keys();
    await Promise.all(keys
      .filter(key => key.startsWith('ti83-ce-') && key !== CACHE_NAME)
      .map(key => caches.delete(key)));
    await self.clients.claim();
  })());
});

self.addEventListener('fetch', event => {
  const request = event.request;
  if (request.method !== 'GET') return;
  const url = new URL(request.url);
  if (url.origin !== self.location.origin) return;

  // Pour la navigation, essayer le réseau afin de récupérer la dernière interface,
  // puis utiliser la copie locale si l'appareil est hors ligne.
  if (request.mode === 'navigate') {
    event.respondWith((async () => {
      const cache = await caches.open(CACHE_NAME);
      try {
        const response = await fetch(request);
        if (response && response.ok) {
          await cache.put('./index.html', response.clone());
        }
        return response;
      } catch (_) {
        return (await cache.match(request)) ||
          (await cache.match('./index.html')) ||
          Response.error();
      }
    })());
    return;
  }

  // JS, WASM et icônes : cache prioritaire, indispensable au démarrage sans réseau.
  event.respondWith((async () => {
    const cache = await caches.open(CACHE_NAME);
    const cached = await cache.match(request);
    if (cached) return cached;
    try {
      const response = await fetch(request);
      if (response && response.ok) await cache.put(request, response.clone());
      return response;
    } catch (_) {
      return Response.error();
    }
  })());
});
