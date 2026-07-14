# Nautilus Exporter

🌍 Leia este documento em:
- 🇺🇸 [English](README.md)
- 🇪🇸 [Español](README.es.md)

---

**Este projeto é intencionalmente pequeno.**

O Nautilus Exporter adiciona um submenu **"Exportar para"** ao GNOME Files (Nautilus), permitindo converter imagens diretamente pelo menu de contexto.

Atualmente são suportados os formatos:

- PNG
- JPEG
- WebP
- AVIF

A imagem convertida é criada no mesmo diretório da original, preservando suas dimensões e utilizando a conversão padrão do ImageMagick.

---

## Por que este projeto existe?

As versões mais recentes do GNOME removeram as opções simples de conversão de imagens do Nautilus.

Converter um arquivo `.webp` para `.jpg`, ou um `.png` para `.webp`, passou a exigir outro programa ou o terminal.

O Nautilus Exporter nasceu para devolver essa funcionalidade, mantendo a experiência simples e rápida.

Sem janelas.

Sem configurações.

Sem opções desnecessárias.

Apenas:

```
Botão direito
└── Exportar para
    ├── PNG
    ├── JPEG
    ├── WebP
    └── AVIF
```

![Nautilus Exporter](./resources/screenshot.png)

A filosofia do projeto é simples:

> Faça uma única coisa. E faça bem.

O Nautilus Exporter não pretende substituir editores de imagem como o GIMP. Seu objetivo é apenas converter imagens rapidamente, diretamente pelo gerenciador de arquivos.

---

## Dependências

### Execução

- GNOME Files (Nautilus) 50+
- ImageMagick

Ubuntu:

```bash
sudo apt install imagemagick
```

### Compilação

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

## Compilando

```bash
meson setup build
meson compile -C build
```

---

## Instalando

```bash
sudo meson install -C build
nautilus -q
```

Abra novamente o Nautilus.

---

## Licença

MIT