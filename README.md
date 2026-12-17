# kaysera QMK keymap

External QMK userspace for the `pandakb/lily58` keyboard, with the `kaysera` keymap.

![Keymap layers](keymap-drawer/lily58.svg)

## Layout

- Keyboard definition: [Kaysera/qmk_lily58](https://github.com/Kaysera/qmk_lily58) branch `pandakb-lily58`
- Keymap: `keyboards/pandakb/lily58/keymaps/kaysera/`
- Build target: `pandakb/lily58:kaysera` (see `qmk.json`)
- Community module: `getreuer/select_word` (`modules/getreuer` submodule)

## Build

```sh
git clone --recurse-submodules git@github.com:Kaysera/qmk_userspace.git
git clone -b pandakb-lily58 git@github.com:Kaysera/qmk_lily58.git
cd qmk_lily58
QMK_USERSPACE=/path/to/qmk_userspace qmk compile -kb pandakb/lily58 -km kaysera
```

Or configure the userspace globally and build from the QMK checkout:

```sh
qmk config user.overlay_dir=/path/to/qmk_userspace
qmk compile -kb pandakb/lily58 -km kaysera
```

## Keymap diagram

`keymap-drawer/lily58.svg` is generated automatically by `.github/workflows/draw-keymap.yml` on every change to the keymap, using [keymap-drawer](https://github.com/caksoylar/keymap-drawer).

Manual regeneration:

```sh
keymap -c keymap-drawer/config.yaml draw \
  keymap-drawer/keymap.yaml keymap-drawer/combos.yaml \
  -j keymap-drawer/lily58_info.json -l LAYOUT \
  -o keymap-drawer/lily58.svg
```
