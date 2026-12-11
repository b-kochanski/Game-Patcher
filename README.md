# Game Patcher

Early C++ and Qt Quick prototype built while learning Qt. This first milestone
connects a QML interface to a C++ controller and tests HTTP requests against a
local server.

## What works

- The QML button starts an update check through the C++ controller.
- A separate downloader fetches a JSON manifest from localhost using Qt Network.
- The controller displays the server version and file count, reads file metadata,
  and reports network errors in the window.

This milestone covers the manifest check. Comparing local files, verifying their
SHA-256 digests, applying updates, and generating manifests are future work.

## Run the demo

1. Open `CMakeLists.txt` in Qt Creator. Select a desktop kit with Qt 6.10 or
   later, Qt Quick, and Qt Network. The prototype was built on Windows with
   Qt 6.12.1 and MinGW.
2. With Python 3 available, run this from the repository root:

   ~~~powershell
   python -m http.server 8000 --bind 127.0.0.1 --directory demo/server
   ~~~
3. Run `appGamePatcher` from Qt Creator and click the update check button.
   The demo manifest and its sample file are in `demo/server`.

To be continued...
