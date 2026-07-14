nautilus_dep = dependency('libnautilus-extension-4')
glib_dep = dependency('glib-2.0')
gobject_dep = dependency('gobject-2.0')
gio_dep = dependency('gio-2.0')

nautilus_extension_dir = nautilus_dep.get_variable(
  pkgconfig: 'extensiondir',
)

message('Nautilus extension directory: ' + nautilus_extension_dir)

shared_module(
  'nautilus-exporter',
  'nautilus-exporter.c',
  dependencies: [
    nautilus_dep,
    glib_dep,
    gobject_dep,
    gio_dep,
  ],
  install: true,
  install_dir: nautilus_extension_dir,
  name_prefix: 'lib',
)