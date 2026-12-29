# Horse Game

![Horse Game • You and Your Fine Horse](media/preview.webp)

Someone untied your rope. Now you’re alone in the snow with Grandpa’s horse, and the ranch is in danger. Can you find out who did it and save your home?

**[Download the offline game](https://github.com/IgnatPobal505/Horse-Game/raw/refs/heads/main/offline/Horse%20Game.html)** · [Watch or download the trailer](https://github.com/IgnatPobal505/Horse-Game/raw/refs/heads/main/media/trailer1.mp4) · [iPhone and iPad project](ios/) · [App Store kit](app-store/)

## Choose your ride

**Story** follows you and your horse through **60 chapters** in three books. Solve the mystery of the rope, reopen Grandpa’s road over Silver Pass and lead the last wild herd home.

In **Explore**, roam five lands at your own pace. Board a steam train, look for wildlife and see if you can find all 12 golden horseshoes.

In **Games**, pick from 26 activities plus **Practice**. Try **Skill → Train jump** to leap across 44 wagons or **Rides → Calm ride** to set your own pace.

Choose **Care** on the main menu to stroke your horse, brush his coat or whistle to him. Try the five treats to find his favourite.

## Your first ride

1. Choose **Games → Rides → Practice**, then tap **Ride** to learn the controls.
2. To start the adventure, choose **Story → Ride**. The first chapter is **One horse**.
3. The game saves automatically on your device. To keep a separate save, choose **Story**, tap the chapter title above **Ride**, then choose **Your saves → Save now**. You have three slots.

[Version 1.0](docs/RELEASE.md) · [Rides, games and horse care](docs/FEATURES.md) · [Known issues](docs/KNOWN_BUGS.md)

<p align="center">
  <img alt="Exploring the green valley" src="media/thumbnail.webp" width="26%">
  <img alt="Jumping between train wagons" src="media/thumbnail2.webp" width="26%">
  <img alt="Looking back at the wolves" src="media/thumbnail3.webp" width="26%">
</p>

## Play

**iPhone and iPad** — Download and extract the [repository ZIP](https://github.com/IgnatPobal505/Horse-Game/archive/refs/heads/main.zip) or clone this repository. Open [HorseGame.xcodeproj](ios/HorseGame.xcodeproj) in Xcode. The game is already bundled. Choose an iOS 16 or newer simulator and press **Run**. For a physical device, choose the signing team under **Signing & Capabilities**. The [release checklist](app-store/2%20APP%20STORE.txt) covers testing and submission.

**Computer** — Save [Horse Game.html](https://github.com/IgnatPobal505/Horse-Game/raw/refs/heads/main/offline/Horse%20Game.html) and open it in a browser. It contains the game, models, textures, music and sounds in a single file.

**Local website** — From the repository root, run `python3 build.py --serve` (Windows `py build.py --serve`). Open [localhost on port 8000](http://localhost:8000/). Use Ctrl+C to stop the server.

| Action | Phone or tablet | Computer |
| --- | --- | --- |
| Ride and turn in Explore | Push the stick | W, A, S, D or arrow keys |
| Steer on a trail | Slide left or right | A or D |
| Jump | Jump button or tap on a trail | Space |
| Gallop | Hold the big round button | Hold Shift |
| Stop in Explore | Stop button | S |
| Duck on a trail | Swipe down | S |
| Dismount, mount or get up | Middle button | E |
| Map in Explore | Map, then Ride on | M to open or close |
| Look back on a trail | Hold Look back | Hold Q |
| Pause | Pause button | Escape |

## Edit and rebuild

Edit [the game code](src/game.js) or [the page layout](src/page.html). Run `python3 build.py` with Python 3.8 or newer to regenerate **all three versions**. Commit the source and the regenerated files together. The build replaces the generated folders, so keep changes in the inputs.

Run `python3 tools/check_release.py` before sharing a build. It compares the packaged games to a clean build in a temporary folder and lists any differences.

| Folder | Contents |
| --- | --- |
| [src](src/) | Gameplay, interface and [web templates](src/web/) |
| [assets](assets/) and [vendor](vendor/) | Models, textures, music, sound effects and Three.js |
| [ios](ios/) | Swift, app icon, privacy manifest and [bundled game](ios/HorseGame/game/) |
| [web](web/) and [offline](offline/) | Built website and single-file game |
| [media](media/) | [Cover](media/preview.webp), [alternate icon](media/imageicon.png), gameplay previews and trailer |
| [app-store](app-store/) | Listing draft, current artwork, release checklist and separate archive of earlier screenshots |
| [tools/pictures](tools/pictures/) | Original tools used to make the art. The finished assets are included. |
| [docs](docs/) | [Build notes](docs/RELEASE.md), [export test report](docs/TESTS.md) and [performance notes](docs/PERFORMANCE_REPORT.md) |

[Credits](CREDITS.md) · [Three.js license](vendor/LICENSE-three.js.txt)
