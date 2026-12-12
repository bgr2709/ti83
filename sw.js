const CACHE_NAME = 'ti83-ce-cache-v1.0';
const ASSETS = [
  './',
  './index.html',
  './manifest.json',
  './CEmu.js',
  './CEmu.wasm'
];

self.addEventListener('install', (e) => {
  e.waitUntil(
    caches.open(CACHE_NAME).then((cache) => cache.addAll(ASSETS).catch(() => {}))
  );
  self.skipWaiting();
});

self.addEventListener('fetch', (e) => {
  e.respondWith(
    caches.match(e.request).then((res) => res || fetch(e.request))
  );
});
