# Nautilus Exporter

🌍 Read this document in:
- 🇧🇷 [Português (Brasil)](README.pt-BR.md)
- 🇪🇸 [Español](README.es.md)

---

**This is intentionally a small project.**

Nautilus Exporter adds an **"Export to"** submenu to GNOME Files (Nautilus), allowing images to be converted directly from the context menu.

Currently supported formats:

- PNG
- JPEG
- WebP
- AVIF

The converted image is created in the same directory as the original, preserving its dimensions and using ImageMagick's default conversion settings.

---

## Why does this project exist?

Recent versions of GNOME removed the simple image conversion options from Nautilus.

Converting a `.webp` file to `.jpg`, or a `.png` file to `.webp`, started requiring another application or the terminal.

Nautilus Exporter was created to bring this functionality back while keeping the experience simple and fast.

No dialogs.

No configuration.

No unnecessary options.

Just:

```
Right click
└── Export to
    ├── PNG
    ├── JPEG
    ├── WebP
    └── AVIF
```

![Nautilus Exporter](./resources/screenshot.png)

The project's philosophy is simple:

> Do one thing. And do it well.

Nautilus Exporter is not intended to replace image editors such as GIMP. Its only purpose is to convert images quickly and conveniently, directly from the file manager.

---

## Requirements

### Runtime

- GNOME Files (Nautilus) 50+
- ImageMagick

Ubuntu:

```bash
sudo apt install imagemagick
```

### Build dependencies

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

## Building

```bash
meson setup build
meson compile -C build
```

---

## Installing

```bash
sudo meson install -C build
nautilus -q
```

Open Nautilus again.

---

## License

MIT