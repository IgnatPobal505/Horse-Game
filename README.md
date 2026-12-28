# Horse Game

![Horse Game — Outrun the wolves. Get home.](media/horsegamebanner.webp)

Ride through snowy mountains, leap over fallen trees and collect apples to gallop away from the wolves. Try **Practice** for a ride you can’t lose, explore the **Salt cave**, or race other horses back to the ranch.

[Download the trailer](https://github.com/IgnatPobal505/Horse-Game/raw/refs/heads/main/media/Horse%20Game.mp4) · [Open the App Store kit](app-store/) · [Download the offline game](https://github.com/IgnatPobal505/Horse-Game/raw/refs/heads/main/offline/Horse%20Game.html)

## Find the files

| Folder | What’s inside |
| --- | --- |
| [ios](ios/) | iPhone and iPad project, Swift source, app icon, privacy manifest and bundled game |
| [app-store](app-store/) | Store listing, screenshots, artwork and submission checklist |
| [media](media/) | [Banner](media/horsegamebanner.webp), [app icon](media/appiconhorsegame.webp) and portrait trailer |
| [web](web/) | Browser game, 3D models, textures, music, sound effects and offline cache |
| [offline](offline/) | A single HTML file with the game and all its assets embedded |

## Run the iPhone or iPad app

Open [HorseGame.xcodeproj](ios/HorseGame.xcodeproj) in Xcode. Select an iOS 16 or newer simulator and press **Run**. For a physical device, choose your team under **Signing & Capabilities**.

Slide to steer, tap or swipe up to jump, and swipe down to duck. Collect enough apples to light up **Gallop**. Hold **Look back** to see the wolves.

## Play on a computer

Save [Horse Game.html](https://github.com/IgnatPobal505/Horse-Game/raw/refs/heads/main/offline/Horse%20Game.html) and open the downloaded file in a browser. Steer with the arrow keys, jump with Space, duck with S, and press Enter to gallop.

To run the web version from the repository root, start a local server with `python3 -m http.server 8000 --bind 127.0.0.1 --directory web` and open [localhost:8000](http://localhost:8000/).

## Editing the game

The [iOS game](ios/HorseGame/game/) and [web game](web/) keep separate copies of the assets. Update both copies when changing gameplay. Keep the web page’s manifest and service worker setup specific to the web version. The offline HTML is a separate snapshot.

[Credits](ios/credits.txt) · [Three.js license](ios/LICENSE%20three.js.txt)
