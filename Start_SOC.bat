@echo off
rem Launch Shadow of Chernobyl (IX-Ray 1.0 / SOC) with the game
rem root as the working folder, as the engine expects fsgame.ltx
rem there. Double-clicking bin\XR_3DA.exe directly also works in
rem current builds (the engine now falls back to the folder above
rem bin\), this launcher is kept as a guaranteed entry point.
cd /d "%~dp0"
start "" "bin\XR_3DA.exe" %*
