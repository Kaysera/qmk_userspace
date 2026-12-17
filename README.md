# kaysera QMK keymap

External QMK userspace for the `pandakb/lily58` keyboard, with the `kaysera` keymap.

![Keymap layers](keymap-drawer/lily58.svg)

## Layout

- Keyboard definition: [Kaysera/qmk_lily58](https://github.com/Kaysera/qmk_lily58) branch `pandakb-lily58`
- Keymap: `keyboards/pandakb/lily58/keymaps/kaysera/`
- Build target: `pandakb/lily58:kaysera` (see `qmk.json`)
- Community module: `getreuer/select_word` (`modules/getreuer` submodule)

## Capas

- **Base**: QWERTY normal. Doble toque en `Esc` entra en **Gaming**. Mantener `Bksp` (pulgar izquierdo) activa **Ctrl**; mantener `Espacio` (pulgar derecho) activa **Super**. `SymL`/`SymR` son one-shot: se pulsan una vez y aplican a la siguiente tecla. El combo de los dos pulgares activa **Nav**; los dos `Shift` a la vez envían `Caps`.
- **Nav**: capa de navegación/Hyprland, activada con el combo de los dos pulgares. Las teclas moradas usan **Hyper**, que en Hyprland es `Ctrl + Alt + Super` pulsados a la vez. `Workspace N` cambia de workspace; la leyenda superior `Move to WS N` (con `Shift`) mueve la ventana. Incluye flechas, `Home`/`End`/`PgUp`/`PgDn`, seleccionar palabra y limpiar campo. `Hyper+Space`, `Hyper+Enter` y `Shift+Super+M` no tienen binding en la configuración Lua actual de Hyprland; se muestran con sus teclas originales.
- **Super**: mantener `Espacio` (o `Enter` en Gaming) y pulsar una tecla. Equivale a `Super+tecla` (`Cmd` en macOS; OS Detection intercambia Ctrl/Super). Teclas en azul.
- **Ctrl**: mantener `Bksp` (pulgar izquierdo) y pulsar una tecla. Equivale a `Ctrl+tecla`. Teclas en naranja.
- **SymL / SymR**: capas one-shot de símbolos y F1–F10. El pulgar izquierdo (`SymR`) y el derecho (`SymL`) activan la capa para la siguiente tecla. Amarillo = requiere `Shift`; verde = requiere `AltGr` (layout español). `Deafen`/`Mute` son los atajos globales de Discord (`Shift+Super+F8`/`F9`); `Clear field` borra el contenido del campo; `Select` selecciona palabra.
- **Gaming**: se entra y se sale con doble toque en `Esc`. Mantiene mouse click, play/pause y los modificadores de pulgar (`Espacio`/`Enter` para Super, `Caps` con Shift).

Colores: azul = Super, naranja = Ctrl, amarillo = Shift, verde = AltGr, morado = Alt, turquesa = one-shot, violeta = Hyper.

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
