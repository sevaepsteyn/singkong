"""Serve this folder to this computer only, for the simulator's page: http://127.0.0.1:8000/

Usage: python3 tools/serve.py [port]
Like `python3 -m http.server --bind 127.0.0.1`, but it tells the browser to keep no copy of any file. Without that a
browser goes on using old copies of some of the page's scripts after they change, and the page stops with an error.
It listens on 127.0.0.1 only: the server gives out the whole folder, KingSong's files included.
"""
import functools, http.server, pathlib, sys


# A file handler that forbids the browser to keep what it is given
class Fresh(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header('Cache-Control', 'no-store')
        super().end_headers()

    # The bare address is the simulator's page itself. The page is told that its files are in /sim/web/, so everything
    # else keeps its place
    def do_GET(self):
        if self.path.split('?')[0] != '/': return super().do_GET()
        page = (pathlib.Path(self.directory) / 'sim/web/index.html').read_text().replace('<head>', '<head>\n<base href="/sim/web/">', 1).encode()
        self.send_response(200); self.send_header('Content-Type', 'text/html; charset=utf-8'); self.send_header('Content-Length', str(len(page)))
        self.end_headers(); self.wfile.write(page)


# Serve the project's top folder until stopped
def main():
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8000
    top = pathlib.Path(__file__).resolve().parent.parent
    server = http.server.ThreadingHTTPServer(('127.0.0.1', port), functools.partial(Fresh, directory=str(top)))
    print(f'http://127.0.0.1:{port}/', flush=True)
    server.serve_forever()


if __name__ == '__main__':
    main()
