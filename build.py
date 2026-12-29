#!/usr/bin/env python3
"""Builds Horse Game. Needs only Python 3.8 or newer, nothing to install.

  python3 build.py            build web/, offline/ and the iPhone project
  python3 build.py --serve    build, then play at http://localhost:8000
"""
import base64, functools, hashlib, http.server, json, pathlib, shutil, sys

ROOT = pathlib.Path(__file__).resolve().parent
SRC, ASSETS, VENDOR = (ROOT / n for n in ("src", "assets", "vendor"))
WEB = SRC / "web"
SITE, OFFLINE = ROOT / "web", ROOT / "offline"
THREE = "three.module.min.js"
MIME = {".webp": "image/webp", ".json": "application/json"}

HEAD = """<title>Horse Game</title><meta name="description" content="Ride through five lands, jump on a moving train and find your way home. A 3D horse riding game."><meta property="og:title" content="Horse Game"><meta property="og:image" content="banner.jpg"><link rel="manifest" href="manifest.webmanifest"><link rel="icon" href="icon-192.png"><link rel="apple-touch-icon" href="apple-touch-icon.png"><meta name="apple-mobile-web-app-capable" content="yes"><meta name="mobile-web-app-capable" content="yes"><meta name="apple-mobile-web-app-title" content="Horse Game"><meta name="apple-mobile-web-app-status-bar-style" content="black-translucent"><meta name="theme-color" content="#a9bccf">
<script>if('serviceWorker'in navigator&&(location.protocol==='https:'||location.hostname==='localhost'))addEventListener('load',()=>navigator.serviceWorker.register('sw.js').catch(()=>0))</script>
"""


def page():
    """The game page: the HTML and CSS, then the game code."""
    html = (SRC / "page.html").read_text("utf-8")
    code = (SRC / "game.js").read_text("utf-8")
    return html + '<script type="module">\n' + code + "</script></body></html>"


def game_files():
    return sorted(p for p in ASSETS.iterdir() if p.suffix in MIME)


def copy_game(folder, html):
    if folder.exists():
        shutil.rmtree(folder)
    folder.mkdir(parents=True)
    (folder / "index.html").write_text(html, "utf-8")
    for f in [*game_files(), VENDOR / THREE]:
        shutil.copy(f, folder / f.name)


def build_web(html):
    """web: the website. Works offline after the first visit."""
    out = SITE
    cut = html.index('<meta name="viewport"')
    if "<title>" in html:
        a, b = html.index("<title>"), html.index("</title>") + 8
        html = html[:a] + html[b:]
        cut = html.index('<meta name="viewport"')
    copy_game(out, html[:cut] + HEAD + html[cut:])
    for f in WEB.iterdir():
        if f.name != "sw.template.js":
            shutil.copy(f, out / f.name)
    offline = ["./"] + sorted(f.name for f in out.iterdir() if f.name not in ("banner.jpg", "privacy.html", "support.html"))
    h = hashlib.sha1()
    for name in offline[1:]:
        h.update((out / name).read_bytes())
    sw = (WEB / "sw.template.js").read_text("utf-8")
    (out / "sw.js").write_text(sw.replace("__VERSION__", h.hexdigest()[:10]).replace("__FILES__", json.dumps(offline)), "utf-8")


def build_one_file(html):
    """offline/Horse Game.html: everything in one file. Opens with a double click."""
    b64 = lambda p: base64.b64encode(p.read_bytes()).decode()
    data = ",".join(f'"{f.name}":"data:{MIME[f.suffix]};base64,{b64(f)}"' for f in game_files())
    boot = ("<script>window.DATA={" + data + "};{const f=window.fetch;window.fetch=(u,o)=>DATA[u]?"
            "Promise.resolve({json:async()=>JSON.parse(atob(DATA[u].slice(DATA[u].indexOf(\",\")+1)))}):f(u,o)}</script>"
            '<script type="importmap">{"imports":{"three":"data:text/javascript;base64,' + b64(VENDOR / THREE) + '"}}</script>')
    html = html.replace(f"from './{THREE}'", "from 'three'").replace("texL.load(u,", "texL.load((window.DATA||{})[u]||u,")
    i = html.index('<script type="module">')
    (OFFLINE / "Horse Game.html").write_text(html[:i] + boot + html[i:], "utf-8")


def main():
    html = page()
    OFFLINE.mkdir(exist_ok=True)
    build_web(html)
    build_one_file(html)
    copy_game(ROOT / "ios" / "HorseGame" / "game", html)
    print("Built: web (website), offline/Horse Game.html (one file), ios/HorseGame/game (iPhone and iPad app)")
    if "--serve" in sys.argv:
        print("Play at http://localhost:8000   (stop with Ctrl+C)")
        handler = functools.partial(http.server.SimpleHTTPRequestHandler, directory=str(SITE))
        http.server.ThreadingHTTPServer(("127.0.0.1", 8000), handler).serve_forever()


if __name__ == "__main__":
    main()
