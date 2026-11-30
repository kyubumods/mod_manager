# ModManager

A Mods page on the title screen to enable, disable, configure, install and remove mods. It also installs updates and
modpacks from a signed mod catalog.

## Features

- **Mods page:** click **Mods** on the title screen, just above Exit (in a very small window Exit moves to a corner).
- **My mods:** every mod in the `mods` folder, with filters, a search, and its description, dependencies and options.
- **Enable and disable:** switching a mod off also switches off the mods that need it.
- **Delete:** removes a mod but keeps its settings and saved data.
- **Mod options:** change a mod's settings or reset them to their defaults; Ctrl+click a slider to type a value.
- **Apply:** changes wait until you press **Apply** (options only) or **Apply & Restart**; **Discard** drops them.
- **Undo last apply:** brings back deleted or updated mods only until you next close the game.
- **Install and update:** downloads mods, the mods they need and new versions, ModManager's own included.
- **Modpacks:** sets up an exact list of mod versions and options, after saving your current setup as a profile.
- **Profiles:** **Restore** brings a saved setup back; old mod versions return only while their backups are kept.
- **Verified mark:** the package is exactly one the catalog's owner reviewed; it is no sandbox for what a mod does.
- **Mods by hand:** use **Open mods folder** and drop a mod in; it shows as **New** and loads after a restart.
- **Offline:** the page shows the last good copy of the catalog, and downloads wait.

## Options

| Option | Default | What it does |
|---|---|---|
| `catalog_url` | `https://kyubumods.github.io/catalog/` | Address of the catalog; only one signed with its key is accepted |

Set it on the Mods page under ModManager, or with `config mod_manager catalog_url <address>`.

## Multiplayer

Client-Only

## Requirements

- [Kyubu](https://github.com/kyubumods/kyubu) 1.1.0 or newer

## Getting it

The Kyubu installer downloads it from the mod catalog, and it updates itself from there: choose **Mods** on
the title menu.

## Building

This repository builds against a checkout of the Kyubu repository, with the toolchain Kyubu's
`docs/building.md` describes (MinGW-w64 i686 or MSVC Win32):

```bash
cmake -S <kyubu checkout> -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DKYUBU_MODS=<this folder>
cmake --build build --target mod_manager
```

That build also trusts the test catalog's key, for the tests. A build for players says
`-DKYUBU_RELEASE=ON -DKYUBU_MM_TEST_KEY=OFF`. With `-DKYUBU_BUILD_TESTS=ON` the targets
`mod_manager_test_*` build the unit tests (`ctest --test-dir build -R mod_manager`).

## Licence

MIT, in [LICENSE](LICENSE).
