# Horse Game 1.0 · First version

This first version uses the **Horse Game GitHub.zip** export from the afternoon of 29 December 2026. The [development notes](CHANGELOG.md) record the work leading up to version 1.0. The original rides, story, art, audio, Three.js library and Swift sources are preserved. The final build fixes the Explore map shortcut and replaces an outdated snowy chase description with a summary of the full game.

| File | SHA-256 |
| --- | --- |
| Original source ZIP | `925d0f337d2d5306776c8089655b5c38937cc5a792ab1a859074ff83e2d9d8f1` |
| [src/game.js](../src/game.js) | `d8e29902091af1efe28157591e20313b04746cf0b23f33fb3a231f55ca0e3adb` |
| [src/page.html](../src/page.html) | `039b9f9dca75724ca515bb98d6ba336a170746b620944e97db1d4a127f723d61` |

## Packaging

The repository includes the Xcode game resources, website and standalone HTML. The build reads the website templates from [src/web](../src/web/) and writes the existing distribution paths. It checks for service worker support before enabling the offline cache. The help page uses the current Settings menu. The Xcode project uses version 1.0, build 2. Confirm the next available build number with the publisher.

The icon in Xcode and the web icons come from the same export. The [separately supplied icon](../media/imageicon.png), [cover](../media/preview.webp), three previews and [trailer](../media/trailer1.mp4) are in the media folder. Earlier artwork and store images are kept under the two folders named `previous`.

## Verification

The web, standalone and iOS resources match a clean build of the version 1.0 source. The Swift files passed a syntax check and the project and property lists passed format checks.

The following checks ran in Mac WebKit. The iOS resource test used the game file handler in a temporary host with a simulated save bridge.

| Area | Result |
| --- | --- |
| Explore on all three builds | Started a ride, opened and closed the map with M, then opened it with a simulated touch and chose Ride on. Paused, resumed and returned to the menu. |
| Story on the website | Started the opening scene. |
| Offline Train jump | Reached wagon 1 of 44 at tablet window size. |
| Practice on iOS resources | Reached the first steering exercise. |
| Care and saves on iOS resources | Switched to Brush and Treats, selected an apple, changed a control setting and created a manual save in the test session. |
| Games menu | Counted 26 activities plus Practice across four tabs. |

The [export’s playtest report](TESTS.md) describes separate tests, including full chapters. The native Xcode build, real-device performance, saves, sound, haptics, photo sharing and signing still need device testing. See [known issues](KNOWN_BUGS.md) and the [release checklist](../app-store/2%20APP%20STORE.txt).

## Checking a new build

Run `python3 tools/check_release.py` from the project root. It rebuilds in a temporary folder and compares each file without changing your checkout. After editing the source, run `python3 build.py`, repeat the check and commit the source and rebuilt versions together.
