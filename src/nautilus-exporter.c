#include <gio/gio.h>
#include <glib-object.h>
#include <nautilus-extension.h>
#include <string.h>

typedef struct {
    GObject parent_instance;
} NautilusExporter;

typedef struct {
    GObjectClass parent_class;
} NautilusExporterClass;

typedef struct {
    GList *files;
    char *extension;
} ExportAction;


static void
export_action_free(gpointer data,
                   GClosure *closure)
{
    ExportAction *action = data;

    (void) closure;

    nautilus_file_info_list_free(action->files);
    g_free(action->extension);
    g_free(action);
}


static gboolean
file_is_local_image(NautilusFileInfo *file)
{
    GFile *location;
    char *path;
    char *mime_type;
    gboolean valid;

    if (nautilus_file_info_is_directory(file)) {
        return FALSE;
    }

    mime_type = nautilus_file_info_get_mime_type(file);

    if (mime_type == NULL || !g_str_has_prefix(mime_type, "image/")) {
        g_free(mime_type);
        return FALSE;
    }

    g_free(mime_type);

    location = nautilus_file_info_get_location(file);

    if (location == NULL) {
        return FALSE;
    }

    path = g_file_get_path(location);
    valid = path != NULL;

    g_free(path);
    g_object_unref(location);

    return valid;
}


static gboolean
all_files_are_local_images(GList *files)
{
    if (files == NULL) {
        return FALSE;
    }

    for (GList *node = files; node != NULL; node = node->next) {
        NautilusFileInfo *file = NAUTILUS_FILE_INFO(node->data);

        if (!file_is_local_image(file)) {
            return FALSE;
        }
    }

    return TRUE;
}


static char *
get_file_stem(const char *basename)
{
    const char *dot;

    dot = strrchr(basename, '.');

    /*
     * Arquivos como ".imagem" não possuem uma extensão normal.
     */
    if (dot == NULL || dot == basename) {
        return g_strdup(basename);
    }

    return g_strndup(basename, dot - basename);
}


static char *
build_available_destination(const char *source_path,
                            const char *extension)
{
    char *directory;
    char *basename;
    char *stem;
    char *candidate;
    unsigned int counter;

    directory = g_path_get_dirname(source_path);
    basename = g_path_get_basename(source_path);
    stem = get_file_stem(basename);

    candidate = g_strdup_printf(
        "%s%c%s.%s",
        directory,
        G_DIR_SEPARATOR,
        stem,
        extension
    );

    /*
     * Não sobrescreve nem mesmo quando a origem já possui
     * o formato escolhido.
     */
    if (g_strcmp0(candidate, source_path) != 0 &&
        !g_file_test(candidate, G_FILE_TEST_EXISTS)) {
        g_free(directory);
        g_free(basename);
        g_free(stem);

        return candidate;
    }

    g_free(candidate);

    for (counter = 1; ; counter++) {
        candidate = g_strdup_printf(
            "%s%c%s-exported-%u.%s",
            directory,
            G_DIR_SEPARATOR,
            stem,
            counter,
            extension
        );

        if (!g_file_test(candidate, G_FILE_TEST_EXISTS)) {
            break;
        }

        g_free(candidate);
    }

    g_free(directory);
    g_free(basename);
    g_free(stem);

    return candidate;
}


static const char *
find_converter(void)
{
    static char *converter = NULL;
    static gsize initialized = 0;

    if (g_once_init_enter(&initialized)) {
        if (g_find_program_in_path("magick") != NULL) {
            converter = g_strdup("magick");
        } else if (g_find_program_in_path("convert") != NULL) {
            converter = g_strdup("convert");
        }

        g_once_init_leave(&initialized, 1);
    }

    return converter;
}


static void
export_file(const char *source_path,
            const char *destination_path)
{
    const char *converter;
    char *argv[4];
    GError *error = NULL;

    converter = find_converter();

    if (converter == NULL) {
        g_warning(
            "Nautilus Exporter: ImageMagick not found"
        );

        return;
    }

    argv[0] = (char *) converter;
    argv[1] = (char *) source_path;
    argv[2] = (char *) destination_path;
    argv[3] = NULL;

    if (!g_spawn_async(
            NULL,
            argv,
            NULL,
            G_SPAWN_SEARCH_PATH,
            NULL,
            NULL,
            NULL,
            &error)) {
        g_warning(
            "Nautilus Exporter: fail export '%s': %s",
            source_path,
            error->message
        );

        g_clear_error(&error);
        return;
    }

    g_message(
        "Nautilus Exporter: exporting '%s' to '%s'",
        source_path,
        destination_path
    );
}


static void
on_export_activate(NautilusMenuItem *menu_item,
                   gpointer user_data)
{
    ExportAction *action = user_data;

    (void) menu_item;

    for (GList *node = action->files;
         node != NULL;
         node = node->next) {
        NautilusFileInfo *file;
        GFile *location;
        char *source_path;
        char *destination_path;

        file = NAUTILUS_FILE_INFO(node->data);
        location = nautilus_file_info_get_location(file);

        if (location == NULL) {
            continue;
        }

        source_path = g_file_get_path(location);
        g_object_unref(location);

        if (source_path == NULL) {
            continue;
        }

        destination_path = build_available_destination(
            source_path,
            action->extension
        );

        export_file(source_path, destination_path);

        g_free(destination_path);
        g_free(source_path);
    }
}


static NautilusMenuItem *
create_format_item(const char *id,
                   const char *label,
                   const char *extension,
                   GList *files)
{
    NautilusMenuItem *item;
    ExportAction *action;
    char *name;
    char *tip;

    name = g_strdup_printf(
        "NautilusExporter::ExportTo%s",
        id
    );

    tip = g_strdup_printf(
        "Export images to %s",
        label
    );

    item = nautilus_menu_item_new(
        name,
        label,
        tip,
        NULL
    );

    action = g_new0(ExportAction, 1);
    action->files = nautilus_file_info_list_copy(files);
    action->extension = g_strdup(extension);

    g_signal_connect_data(
        item,
        "activate",
        G_CALLBACK(on_export_activate),
        action,
        export_action_free,
        0
    );

    g_free(name);
    g_free(tip);

    return item;
}


static GList *
nautilus_exporter_get_file_items(NautilusMenuProvider *provider,
                                 GList *files)
{
    NautilusMenuItem *root_item;
    NautilusMenu *submenu;

    (void) provider;

    if (!all_files_are_local_images(files)) {
        return NULL;
    }

    root_item = nautilus_menu_item_new(
        "NautilusExporter::ExportTo",
        "Export to",
        "Convert the selected images to another format",
        NULL
    );

    submenu = nautilus_menu_new();

    nautilus_menu_append_item(
        submenu,
        create_format_item("PNG", "PNG", "png", files)
    );

    nautilus_menu_append_item(
        submenu,
        create_format_item("JPEG", "JPEG", "jpg", files)
    );

    nautilus_menu_append_item(
        submenu,
        create_format_item("WebP", "WebP", "webp", files)
    );

    nautilus_menu_append_item(
        submenu,
        create_format_item("AVIF", "AVIF", "avif", files)
    );

    nautilus_menu_item_set_submenu(root_item, submenu);

    g_object_unref(submenu);

    return g_list_append(NULL, root_item);
}


static void
menu_provider_iface_init(NautilusMenuProviderInterface *iface)
{
    iface->get_file_items = nautilus_exporter_get_file_items;
}


G_DEFINE_DYNAMIC_TYPE_EXTENDED(
    NautilusExporter,
    nautilus_exporter,
    G_TYPE_OBJECT,
    0,
    G_IMPLEMENT_INTERFACE_DYNAMIC(
        NAUTILUS_TYPE_MENU_PROVIDER,
        menu_provider_iface_init
    )
)


static void
nautilus_exporter_class_init(NautilusExporterClass *klass)
{
    (void) klass;
}


static void
nautilus_exporter_class_finalize(NautilusExporterClass *klass)
{
    (void) klass;
}


static void
nautilus_exporter_init(NautilusExporter *self)
{
    (void) self;
}


G_MODULE_EXPORT void
nautilus_module_initialize(GTypeModule *module)
{
    nautilus_exporter_register_type(module);

    g_message("Nautilus Exporter: loaded");
}


G_MODULE_EXPORT void
nautilus_module_shutdown(void)
{
    g_message("Nautilus Exporter: loaded");
}


G_MODULE_EXPORT void
nautilus_module_list_types(const GType **types,
                           int *num_types)
{
    static GType type_list[1];

    type_list[0] = nautilus_exporter_get_type();

    *types = type_list;
    *num_types = 1;
}