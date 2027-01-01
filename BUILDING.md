# Сборка IX-Ray 1.4 для S.T.A.L.K.E.R.: Shadow of Chernobyl

Этот репозиторий — форк **IX-Ray 1.0 для SOC** (`ixray-1.0-stsoc-ForMod`).
Собирается **только одна конфигурация**: IX-Ray 1.4 для
S.T.A.L.K.E.R.: Shadow of Chernobyl (далее — SOC). Вариантов для Clear Sky
(1.5) и Call of Pripyat (1.6) в репозитории нет, и CI их никогда не собирает.

## Удалённая сборка (GitHub Actions)

Файл: [`.github/workflows/build-engine.yml`](.github/workflows/build-engine.yml)

| Параметр | Значение |
| --- | --- |
| Runner | `windows-2022` (жёстко зафиксирован, **не** `windows-latest`) |
| Решение | `IXRay.sln` |
| Платформа | `Win32` (движок SOC 32-битный, других платформ в решении нет) |
| Конфигурации | только `Release` (Debug/Mixed в CI временно не собираются; локально доступны через `build.ps1`) |
| Flavor | `ixray-1.4-soc` |
| Артефакты | `ixray-1.4-soc-binaries-*`, `ixray-1.4-soc-symbols-*`, `ixray-1.4-soc-libraries-*` |

Что важно знать:

- `runs-on: windows-2022` прописан прямо в job, без матрицы по ОС:
  случайная подмена на `windows-latest` невозможна — workflow падает на
  шаге *Verify target flavor and runner pin*, если значение `runs-on`
  перестанет быть `windows-2022`.
- Сборка запускается на каждый push/PR, затронувший `src/`, `gamedata/`,
  `sdk/`, `*.sln`, `*.props`/`*.targets`, `.vsconfig` или сам workflow,
  а также вручную (`workflow_dispatch`).
- После сборки шаг *Verify build outputs* падает, если в
  `bin\Win32\<Configuration>` не оказалось ни одного `.exe`/`.dll`.
- Готовые бинарники, символы (`.pdb`) и библиотеки (`.lib`/`.exp`)
  скачиваются со страницы соответствующего workflow run (раздел Artifacts).

## Ветка работы

Все изменения коммитятся в рабочую ветку форка:

```text
arena/84222e25-ixray-1-0-stsoc-formod
```

Она создана от базовой ветки `ForMod` (совпадает с `default`, коммит
`a11547a`). Прямые коммиты в `default`/`ForMod` не делаются — каждая
отправка в рабочую ветку автоматически запускает CI.

## Локальная сборка (Windows)

### Требования

- Windows + **Visual Studio 2022** с рабочей нагрузкой «Разработка
  классических приложений C++». Точный набор компонентов зафиксирован в
  [`.vsconfig`](.vsconfig): VC Tools x86/x64 (toolset **v143**),
  ATL/MFC, redistributable, **Windows 10 SDK 19041**.
  VS подхватит `.vsconfig` при открытии решения / через
  *Tools → Get Tools and Features*.
- `nuget.exe` в `PATH` (идёт с Visual Studio либо скачивается с
  <https://www.nuget.org/downloads>) — нужен для `nuget restore IXRay.sln`.

### Команды

В корне репозитория (PowerShell):

```powershell
.\build.ps1                              # Release|Win32 (по умолчанию)
.\build.ps1 -Configuration Debug
.\build.ps1 -Configuration Mixed
.\build.ps1 -SkipNuGetRestore            # если пакеты уже восстановлены
```

Скрипт `build.ps1` повторяет шаги CI: находит MSBuild через `vswhere`
(Visual Studio 2022), восстанавливает NuGet-пакеты и собирает
`IXRay.sln` с теми же параметрами. Результат:

```text
bin\Win32\<Configuration>\*.exe / *.dll   (бинарники)
lib\Win32\<Configuration>\*.pdb / *.lib   (символы и библиотеки)
```

Эквивалент вручную:

```powershell
nuget restore IXRay.sln
msbuild IXRay.sln -p:Configuration=Release -p:Platform=Win32 -maxCpuCount -nologo
```

В VS Code те же конфигурации доступны как задачи
*Build IX-Ray 1.4 SOC (Release/Debug/Mixed)* (`.vscode/tasks.json`),
задача по умолчанию — Release.

> Установка готовой сборки в игру (что качать и куда класть) —
> см. [INSTALL.md](INSTALL.md).
>
> Платформа только Win32: в `IXRay.sln` нет x64-конфигураций, движок
> SOC (X-Ray 1.0) — 32-битный. Попытка собрать `x64` локально или в CI
> не поддерживается намеренно.
