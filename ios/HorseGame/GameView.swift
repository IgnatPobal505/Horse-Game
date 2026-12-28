import SwiftUI
import UIKit
import WebKit

struct GameView: UIViewControllerRepresentable {
    func makeUIViewController(context: Context) -> GameController { GameController() }
    func updateUIViewController(_ controller: GameController, context: Context) {}
}

/// Shows the game. All game files are inside the app, so it works without internet.
final class GameController: UIViewController {
    private var web: WKWebView!
    private let bridge = Bridge()
    private let light = UIImpactFeedbackGenerator(style: .light)
    private let medium = UIImpactFeedbackGenerator(style: .medium)
    private let heavy = UIImpactFeedbackGenerator(style: .heavy)
    private let startPage = URL(string: "horsegame://app/index.html")!

    override func viewDidLoad() {
        super.viewDidLoad()
        view.backgroundColor = UIColor(named: "LaunchColor")

        let setup = WKWebViewConfiguration()
        setup.setURLSchemeHandler(GameFiles(), forURLScheme: "horsegame")
        setup.mediaTypesRequiringUserActionForPlayback = []
        setup.allowsInlineMediaPlayback = true
        setup.userContentController.add(bridge, name: "app")
        bridge.onMessage = { [weak self] message in self?.handle(message) }

        web = WKWebView(frame: view.bounds, configuration: setup)
        web.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        web.isOpaque = false
        web.backgroundColor = UIColor(named: "LaunchColor")
        web.scrollView.isScrollEnabled = false
        web.scrollView.bounces = false
        web.scrollView.contentInsetAdjustmentBehavior = .never
        web.allowsLinkPreview = false
        web.navigationDelegate = self
        view.addSubview(web)
        start()
    }

    /// Gives the page its saved data, then opens the game.
    private func start() {
        let content = web.configuration.userContentController
        content.removeAllUserScripts()
        content.addUserScript(WKUserScript(source: Save.script(), injectionTime: .atDocumentStart, forMainFrameOnly: true))
        web.load(URLRequest(url: startPage))
    }

    private func handle(_ message: [String: Any]) {
        switch message["a"] as? String {
        case "save":
            if let key = message["k"] as? String, let value = message["v"] as? String {
                Save.set(key, value)
            }
        case "tap":
            let strength = (message["n"] as? NSNumber)?.doubleValue ?? 0.5
            if strength < 0.3 {
                light.impactOccurred()
            } else if strength < 0.7 {
                medium.impactOccurred()
            } else {
                heavy.impactOccurred()
            }
        case "photo":
            if let text = message["u"] as? String { share(text) }
        default:
            break
        }
    }

    private func share(_ dataURL: String) {
        guard presentedViewController == nil,
              let comma = dataURL.firstIndex(of: ","),
              let data = Data(base64Encoded: String(dataURL[dataURL.index(after: comma)...])),
              let image = UIImage(data: data) else { return }
        let sheet = UIActivityViewController(activityItems: [image], applicationActivities: nil)
        sheet.popoverPresentationController?.sourceView = view
        sheet.popoverPresentationController?.sourceRect = CGRect(x: view.bounds.midX, y: view.bounds.maxY - 80, width: 1, height: 1)
        present(sheet, animated: true)
    }
}

extension GameController: WKNavigationDelegate {
    /// The game never leaves its own page.
    func webView(_ webView: WKWebView, decidePolicyFor navigationAction: WKNavigationAction) async -> WKNavigationActionPolicy {
        let scheme = navigationAction.request.url?.scheme
        return scheme == "horsegame" || scheme == "about" ? .allow : .cancel
    }

    /// If the phone ran out of memory, open the game again instead of showing an empty screen.
    func webViewWebContentProcessDidTerminate(_ webView: WKWebView) {
        start()
    }
}

/// Passes messages from the game without keeping the screen in memory.
private final class Bridge: NSObject, WKScriptMessageHandler {
    var onMessage: (([String: Any]) -> Void)?

    func userContentController(_ userContentController: WKUserContentController, didReceive message: WKScriptMessage) {
        if let body = message.body as? [String: Any] { onMessage?(body) }
    }
}

/// Stars, medals and settings. They stay on this device only.
private enum Save {
    private static let name = "save"

    private static var all: [String: String] {
        UserDefaults.standard.dictionary(forKey: name) as? [String: String] ?? [:]
    }

    static func set(_ key: String, _ value: String) {
        var data = all
        data[key] = value
        UserDefaults.standard.set(data, forKey: name)
    }

    static func script() -> String {
        var saved = "{}"
        if let data = try? JSONSerialization.data(withJSONObject: all),
           let text = String(data: data, encoding: .utf8) {
            saved = text
        }
        return """
        (() => {
          const raw = \(saved), d = {}, send = m => window.webkit.messageHandlers.app.postMessage(m);
          for (const k in raw) { try { d[k] = JSON.parse(raw[k]) } catch (e) {} }
          window.APP = {
            get: k => d[k],
            set: (k, v) => { d[k] = v; const t = JSON.stringify(v); if (t !== undefined) send({ a: 'save', k: String(k), v: t }) },
            tap: n => send({ a: 'tap', n: Number(n) || 0 }),
            photo: u => send({ a: 'photo', u })
          };
        })();
        """
    }
}
