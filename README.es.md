# Nautilus Exporter

🌍 Lea este documento en:
- 🇺🇸 [English](README.md)
- 🇧🇷 [Português (Brasil)](README.pt-BR.md)

---

**Este es intencionalmente un proyecto pequeño.**

Nautilus Exporter agrega un submenú **"Exportar a"** al administrador de archivos GNOME Files (Nautilus), permitiendo convertir imágenes directamente desde el menú contextual.

Actualmente se admiten los siguientes formatos:

- PNG
- JPEG
- WebP
- AVIF

La imagen convertida se crea en el mismo directorio que la original, conservando sus dimensiones y utilizando la conversión predeterminada de ImageMagick.

---

## ¿Por qué existe este proyecto?

Las versiones recientes de GNOME eliminaron las opciones simples para convertir imágenes desde Nautilus.

Convertir un archivo `.webp` a `.jpg`, o un `.png` a `.webp`, pasó a requerir otra aplicación o el uso de la terminal.

Nautilus Exporter fue creado para recuperar esa funcionalidad manteniendo una experiencia simple y rápida.

Sin ventanas.

Sin configuraciones.

Sin opciones innecesarias.

Simplemente:

```
Clic derecho
└── Exportar a
    ├── PNG
    ├── JPEG
    ├── WebP
    └── AVIF
```

![Nautilus Exporter](./resources/screenshot.png)

La filosofía del proyecto es sencilla:

> Haz una sola cosa. Y hazla bien.

Nautilus Exporter no pretende reemplazar editores de imágenes como GIMP. Su único objetivo es convertir imágenes rápidamente desde el administrador de archivos.

---

## Requisitos

### Ejecución

- GNOME Files (Nautilus) 50+
- ImageMagick

Ubuntu:

```bash
sudo apt install imagemagick
```

### Compilación

```bash
sudo apt install \
    build-essential \
    meson \
    ninja-build \
    pkg-config \
    libnautilus-extension-dev \
    libglib2.0-dev
```

---

## Compilación

```bash
meson setup build
meson compile -C build
```

---

## Instalación

```bash
sudo meson install -C build
nautilus -q
```

Abra Nautilus nuevamente.

---

## Licencia

MIT