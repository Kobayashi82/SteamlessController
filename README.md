<div align="center">

# 🎮 SteamlessController

**El Steam Controller como un mando normal, sin Steam.**

Fork de [SteamlessController](https://github.com/ddeverill/SteamlessController), de Dylan Deverill,<br>
con ajustes del giroscopio y del acelerómetro para usarlo en emuladores.

**Español** · [English](README.en.md)

</div>

## Qué es

Una aplicación pequeña de la bandeja del sistema que quita el modo teclado y ratón del Steam Controller (*lizard mode*) y lo presenta como un mando virtual de Xbox 360 o de PlayStation con [ViGEmBus](https://github.com/nefarius/ViGEmBus), para que funcione en cualquier juego o emulador sin tener Steam abierto. Funciona con el receptor, por cable y por Bluetooth, y puede convivir con Steam.

Tiene reasignación de los botones traseros y los trackpads, perfiles por juego, modos automáticos y apagado del mando con Steam + Y. El detalle de todo, en el [README original](README.en.md#steamlesscontroller-original-readme) (en inglés).

## Qué cambia en este fork

Todo está en la rama `movimiento`; `main` sigue al proyecto original.

- **Acelerómetro con la escala correcta.** El Steam Controller mide 16384 por g y el mando de PS4 8192; ahora se convierte en vez de pasarlo tal cual (los emuladores veían 2 g en reposo).
- **Ajustes del giroscopio por perfil**: sensibilidad, zona muerta (°/s) y suavizado (ms), en una sección *Motion* nueva de *Customize Controls*. Por defecto no cambia nada.
- **Sin mandos virtuales duplicados.** Si el mando vuelve por otro canal (receptor, cable o Bluetooth) mientras el anterior sigue callado, se retira el mando virtual del canal viejo en vez de crear un segundo.

## Instalar

Descarga `SteamlessController-Setup-<versión>.exe` de la [última versión](https://gitea.kobayashi82.net/Kobayashi82/SteamlessController/releases/latest) y ábrelo. Instala también el controlador ViGEmBus si no lo tienes.

El instalador de este fork **no está firmado** (el original lo firma SignPath con su certificado), así que Windows SmartScreen puede avisar la primera vez: **Más información → Ejecutar de todas formas**.

Requisitos: Windows 10 u 11 de 64 bits y un Steam Controller (el de 2015).

## Compilar

Hace falta Visual Studio con *Desarrollo para el escritorio con C++*, CMake 3.20 o más nuevo y el SDK de Windows 10.0.22000 o más nuevo.

```bat
cmake -B build/release -G "Visual Studio 18 2025"
cmake --build build/release --config Release --target SteamlessController
```

Con Visual Studio 2022, el generador es `"Visual Studio 17 2022"`. Para el instalador hacen falta además los otros dos ejecutables (`SteamlessDeviceCycle` y `ViGEmBusProbe`), el instalador de ViGEmBus en `resources\` e [Inno Setup](https://jrsoftware.org/isinfo.php); los pasos están en el [README original](README.en.md#building-the-installer).

## Licencia

[MIT](LICENSE), como el original.
