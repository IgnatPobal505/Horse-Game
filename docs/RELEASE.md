# Ocean update · 29 December 2026

The source for this release is the afternoon **Horse Game GitHub.zip** export. Its [change log](CHANGELOG.md) starts with the Ocean update. The original game logic, page layout, art assets, audio, Three.js files and Swift sources are included unchanged.

| File | SHA-256 |
| --- | --- |
| Original source ZIP | `925d0f337d2d5306776c8089655b5c38937cc5a792ab1a859074ff83e2d9d8f1` |
| [src/game.js](../src/game.js) | `efb0382c82451cd9e7745f6b79718e361e978370f624e72374db707cb96a1bb8` |
| [src/page.html](../src/page.html) | `84bc003a202d3114fe27b089f0f5bb7f81c5bca3e4b3eac7598883a6502b5455` |

## Packaging

The repository includes the Xcode game resources, website and standalone HTML. The build reads the website templates from [src/web](../src/web/) and writes the existing distribution paths. It checks for service worker support before enabling the offline cache. The help page uses the current Settings menu. The Xcode project uses version 1.0, build 2. Confirm the next available build number with the publisher.

The icon in Xcode and the web icons come from the Ocean export. The [separately supplied icon](../media/imageicon.png), [cover](../media/preview.webp), three previews and [trailer](../media/trailer1.mp4) are in the media folder. Earlier artwork and store images are kept under the two folders named `previous`.

## Verification

A separate build of the original export produced byte-identical iOS game resources and standalone HTML. The web game embeds the same JavaScript. The Swift files passed a syntax check and the project and property lists passed format checks.

In a Mac WebKit test window, the local website, single HTML file and iOS game resources each opened **Explore → The ranch → The ocean → Ride** and displayed **The coast** with frames advancing. The iOS resource test used a temporary WebKit host with a simulated save bridge.

These checks cover loading and starting a ride. The [export’s playtest report](TESTS.md) describes separate tests. The native Xcode build, real-device performance, saves, sound, haptics, photo sharing and signing still need device testing. See [known issues](KNOWN_BUGS.md) and the [release checklist](../app-store/2%20APP%20STORE.txt).

## Checking later updates

From the project root run `python3 build.py` and inspect `git status --short`. On an unchanged checkout, the generated files should stay identical. After edits, review and commit the source and its rebuilt versions together.
