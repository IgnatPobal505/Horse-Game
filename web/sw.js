// Keeps the game on the device, so it opens without internet.
const NAME = 'horse-game-314beb1794', FILES = ["./", "apple-touch-icon.png", "bison.json", "far2.webp", "far3.webp", "grass1.webp", "ground1.webp", "icon-192.png", "icon-512.png", "index.html", "land.webp", "manifest.webmanifest", "mat1.webp", "misc.webp", "model3d.json", "mountains2.webp", "music.json", "plants3.webp", "song_chill.json", "song_mountain.json", "song_outlaw.json", "sounds.json", "three.module.min.js", "trees3.webp"];
self.addEventListener('install', e => e.waitUntil(caches.open(NAME).then(c => c.addAll(FILES)).then(() => self.skipWaiting())));
self.addEventListener('activate', e => e.waitUntil(caches.keys().then(k => Promise.all(k.filter(n => n.startsWith('horse-game-') && n !== NAME).map(n => caches.delete(n)))).then(() => self.clients.claim())));
self.addEventListener('fetch', e => {
  if (e.request.method !== 'GET' || new URL(e.request.url).origin !== location.origin) return;
  e.respondWith(caches.open(NAME).then(c => c.match(e.request, { ignoreSearch: true })).then(r => r || fetch(e.request)));
});
