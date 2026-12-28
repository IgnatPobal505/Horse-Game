import Foundation
import WebKit

/// Hands the files in the "game" folder of the app to the game page.
final class GameFiles: NSObject, WKURLSchemeHandler {
    private static let types = [
        "html": "text/html; charset=utf-8",
        "js": "text/javascript; charset=utf-8",
        "json": "application/json",
        "webp": "image/webp"
    ]

    func webView(_ webView: WKWebView, start urlSchemeTask: WKURLSchemeTask) {
        guard let url = urlSchemeTask.request.url,
              let folder = Bundle.main.resourceURL?.appendingPathComponent("game", isDirectory: true) else {
            urlSchemeTask.didFailWithError(URLError(.badURL))
            return
        }
        // Only plain file names from the game folder are allowed.
        let file = folder.appendingPathComponent(url.lastPathComponent)
        guard let type = Self.types[file.pathExtension.lowercased()],
              let data = try? Data(contentsOf: file, options: .mappedIfSafe),
              let answer = HTTPURLResponse(url: url, statusCode: 200, httpVersion: "HTTP/1.1", headerFields: [
                "Content-Type": type,
                "Content-Length": String(data.count),
                "Cache-Control": "no-store"
              ]) else {
            urlSchemeTask.didFailWithError(URLError(.fileDoesNotExist))
            return
        }
        urlSchemeTask.didReceive(answer)
        urlSchemeTask.didReceive(data)
        urlSchemeTask.didFinish()
    }

    // Files are sent in one go, so there is nothing to stop.
    func webView(_ webView: WKWebView, stop urlSchemeTask: WKURLSchemeTask) {}
}
