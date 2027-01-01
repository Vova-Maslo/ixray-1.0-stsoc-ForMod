# X-Ray

Original *X-Ray* 1.0 game engine source codes

## This fork: IX-Ray 1.4 for Shadow of Chernobyl

This repository (`ixray-1.0-stsoc-ForMod`) builds **only IX-Ray 1.4 for
S.T.A.L.K.E.R.: Shadow of Chernobyl (SOC)** — no Clear Sky / Call of
Pripyat variants.

- CI ([`.github/workflows/build-engine.yml`](.github/workflows/build-engine.yml)):
  `windows-2022` runner (pinned, not `windows-latest`), `Win32`,
  `IXRay.sln`, configurations Debug/Mixed/Release, artifacts named
  `ixray-1.4-soc-*`.
- Work branch: `arena/84222e25-ixray-1-0-stsoc-formod`
  (based on `ForMod`/`default`). All changes are committed there.
- Local build: `.\build.ps1 -Configuration Release` — see
  [BUILDING.md](BUILDING.md) for prerequisites (Visual Studio 2022,
  `.vsconfig`) and details.

## License

See [this](LICENSE.md) file for details
