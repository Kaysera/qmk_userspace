# kaysera QMK keymap

External QMK userspace for the `pandakb/lily58` keyboard, with the `kaysera` keymap.

![Keymap layers](keymap-drawer/lily58.svg)

## Layout

- Keyboard definition: [Kaysera/qmk_lily58](https://github.com/Kaysera/qmk_lily58) branch `pandakb-lily58`
- Keymap: `keyboards/pandakb/lily58/keymaps/kaysera/`
- Build target: `pandakb/lily58:kaysera` (see `qmk.json`)
- Community module: `getreuer/select_word` (`modules/getreuer` submodule)

## Capas

- **Base**: QWERTY normal. Doble toque en `Esc` entra en **Gaming**. Mantener `Bksp` (pulgar izquierdo) activa **Ctrl**; mantener `Espacio` no activa ninguna capa. `SymL`/`SymR` son one-shot: se pulsan una vez y aplican a la siguiente tecla. El combo de los dos pulgares activa **Nav**; los dos `Shift` a la vez envían `Caps`.
- **Nav**: capa de navegación/Hyprland, activada con el combo de los dos pulgares. Las teclas moradas usan **Hyper**, que en Hyprland es `Ctrl + Alt + Super` pulsados a la vez. `Workspace N` cambia de workspace; la leyenda superior `Move to WS N` (con `Shift`) mueve la ventana. Incluye flechas, `Home`/`End`/`PgUp`/`PgDn`, seleccionar palabra y `Clear to end`. `Hyper+Space`, `Hyper+Enter` y `Shift+Super+M` no tienen binding en la configuración Lua actual de Hyprland; se muestran con sus teclas originales.
- **Ctrl**: mantener `Bksp` (pulgar izquierdo) y pulsar una tecla. Equivale a `Ctrl+tecla`. Teclas en naranja. No se dibuja en el esquema, pero sigue activa en el firmware.
- **SymL / SymR**: capas one-shot de símbolos y F1–F10. El pulgar izquierdo (`SymR`) y el derecho (`SymL`) activan la capa para la siguiente tecla; la OLED muestra `SymR` o `SymL` según cuál esté activa. El color indica el modificador que hay que mantener mientras pulsas la tecla: **amarillo = Shift** (p. ej. `!` es `Shift+1`) y **verde = AltGr** (p. ej. `|` es `AltGr+1`); el texto superior de la tecla (`Shift`/`AltGr`) también lo indica. `Deafen`/`Mute` son los atajos globales de Discord (`Shift+Super+F8`/`F9`). `Clear to end` (antes `Clear field`) borra desde el cursor hasta el final de la línea/campo con `Shift+End` y `Backspace`. `Select` selecciona palabra.
- **Gaming**: se entra y se sale con doble toque en `Esc`. Mantiene mouse click, play/pause y los modificadores normales (`Ctrl`/`Shift`/`Super`/`Alt`).

La antigua capa **Super** (mantener `Espacio`/`Enter`) se ha retirado; los modificadores siguen disponibles como teclas normales.

**Encoders**: el scroll izquierdo hace scroll de ratón (rueda arriba/abajo); el scroll derecho ajusta el volumen (subir/bajar). En `SymL`/`SymR` el scroll derecho ajusta el brillo RGB.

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
