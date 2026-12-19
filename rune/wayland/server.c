// Test fixture only. No output, seat, renderer or connection to a desktop.
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <wayland-server.h>
#include "xdg-server.h"

static struct wl_resource *surface, *role, *top;
static const char *title, *app;
static int titled, identified, committed, answered, acknowledged;

static struct wl_resource *attached, *callback;
static int damaged, checked;
static const char *reference;
static FILE *stream;
static struct wl_resource *held;
static int width = 1120, height = 740, total;
static uint32_t serial = 0xf1234567u;

static void configure(void) {
    struct wl_array states;
    wl_array_init(&states);
    uint32_t *state = wl_array_add(&states, sizeof(*state));
    assert(state);
    *state = XDG_TOPLEVEL_STATE_ACTIVATED;
    xdg_toplevel_send_configure(top, width, height, &states);
    wl_array_release(&states);
    xdg_surface_send_configure(role, serial);
}

static void resize(void) {
    uint32_t dims[2];
    assert(fread(dims, sizeof(dims), 1, stream) == 1);
    assert(dims[0] && dims[0] <= 2048 && dims[1] && dims[1] <= 2048);
    if (!committed) {
        assert(dims[0] == (uint32_t)width && dims[1] == (uint32_t)height);
        return;
    }
    if (dims[0] != (uint32_t)width || dims[1] != (uint32_t)height) {
        width = dims[0];
        height = dims[1];
        acknowledged = 0;
        serial++;
        configure();
    }
}

static void attach(struct wl_client *c, struct wl_resource *r, struct wl_resource *b,
                   int32_t x, int32_t y) {
    assert(r == surface && acknowledged && !x && !y && b && !attached);
    attached = b;
}
static void damage(struct wl_client *c, struct wl_resource *r, int32_t x, int32_t y,
                   int32_t w, int32_t h) {
    assert(r == surface && !x && !y && w == width && h == height);
    damaged = 1;
}
static void frame(struct wl_client *c, struct wl_resource *r, uint32_t id) {
    assert(r == surface && !callback);
    callback = wl_resource_create(c, &wl_callback_interface, 1, id);
    assert(callback);
}
static void compare_frame(void) {
    assert(reference && damaged && callback && attached && checked < total);
    struct wl_shm_buffer *b = wl_shm_buffer_get(attached);
    assert(b && wl_shm_buffer_get_width(b) == width && wl_shm_buffer_get_height(b) == height);
    assert(wl_shm_buffer_get_stride(b) == width*4 && wl_shm_buffer_get_format(b) == WL_SHM_FORMAT_ARGB8888);
    FILE *file = stream ? stream : fopen(reference, "rb");
    assert(file);
    wl_shm_buffer_begin_access(b);
    const unsigned char *pixels = wl_shm_buffer_get_data(b);
    unsigned char row[8192];
    size_t stride = width * 4;
    for (int y = 0; y < height; ++y) {
        assert(fread(row, 1, stride, file) == stride);
        assert(!memcmp(row, pixels + y * stride, stride));
    }
    wl_shm_buffer_end_access(b);
    ++checked;
    if (held) wl_buffer_send_release(held);
    held = attached;
    if (checked == total) {
        assert(fgetc(file) == EOF && !ferror(file));
        fclose(file);
        wl_buffer_send_release(attached);
    }
    attached = NULL;
    damaged = 0;
    wl_callback_send_done(callback, 100 + checked);
    wl_resource_destroy(callback);
    callback = NULL;
    if (checked < total) resize();
    else if (total > 1) xdg_toplevel_send_close(top);
}

static int closed;
static void disconnected(struct wl_listener *listener, void *data) {
    closed = 1;
}
static struct wl_listener disconnect = { .notify = disconnected };

static void commit(struct wl_client *c, struct wl_resource *r) {
    assert(r == surface && top && titled && identified);
    if (committed) {
        compare_frame();
        return;
    }
    configure();
    committed = 1;
}

static const struct wl_surface_interface draw = {
    .commit = commit, .attach = attach, .damage = damage, .frame = frame,
};

static void create_surface(struct wl_client *c, struct wl_resource *r, uint32_t id) {
    assert(!surface);
    wl_client_add_destroy_listener(c, &disconnect);
    surface = wl_resource_create(c, &wl_surface_interface, 1, id);
    assert(surface);
    wl_resource_set_implementation(surface, &draw, NULL, NULL);
}
static const struct wl_compositor_interface compositor = { .create_surface = create_surface };

static void set_title(struct wl_client *c, struct wl_resource *r, const char *s) {
    assert(r == top && !strcmp(title, s));
    titled = 1;
}
static void set_app(struct wl_client *c, struct wl_resource *r, const char *s) {
    assert(r == top && !strcmp(app, s));
    identified = 1;
}
static const struct xdg_toplevel_interface toplevel = {
    .set_title = set_title, .set_app_id = set_app,
};
static void make_top(struct wl_client *c, struct wl_resource *r, uint32_t id) {
    assert(r == role && !top);
    top = wl_resource_create(c, &xdg_toplevel_interface, 1, id);
    assert(top);
    wl_resource_set_implementation(top, &toplevel, NULL, NULL);
}
static void ack(struct wl_client *c, struct wl_resource *r, uint32_t received) {
    assert(r == role && committed && received == serial && !acknowledged);
    acknowledged = 1;
}
static const struct xdg_surface_interface shell_surface = {
    .get_toplevel = make_top, .ack_configure = ack,
};
static void assign(struct wl_client *c, struct wl_resource *r, uint32_t id, struct wl_resource *s) {
    assert(s == surface && !role);
    role = wl_resource_create(c, &xdg_surface_interface, 1, id);
    assert(role);
    wl_resource_set_implementation(role, &shell_surface, NULL, NULL);
}
static void pong(struct wl_client *c, struct wl_resource *r, uint32_t serial) {
    assert(serial == 0x87654321u);
    answered = 1;
}
static const struct xdg_wm_base_interface shell = {
    .get_xdg_surface = assign, .pong = pong,
};

static void bind_global(struct wl_client *c, void *data, uint32_t version, uint32_t id) {
    const struct wl_interface *type = data;
    assert(version == 1);
    struct wl_resource *r = wl_resource_create(c, type, version, id);
    assert(r);
    if (type == &wl_compositor_interface) {
        wl_resource_set_implementation(r, &compositor, NULL, NULL);
    } else {
        wl_resource_set_implementation(r, &shell, NULL, NULL);
        xdg_wm_base_send_ping(r, 0x87654321u);
    }
}

int main(int argc, char **argv) {
    assert(argc >= 4 && argc <= 6);
    if (argc >= 5) {
        reference = argv[4];
        total = 1;
    }
    if (argc == 6) {
        assert(sscanf(argv[5], "%d", &total) == 1 && total > 1 && total <= 1024);
        stream = fopen(reference, "rb");
        assert(stream);
        resize();
        assert(width == 1120 && height == 740);
    }
    title = argv[2];
    app = argv[3];
    struct wl_display *d = wl_display_create();
    assert(d && wl_display_add_socket(d, argv[1]) == 0);
    assert(wl_display_init_shm(d) == 0);
    assert(wl_global_create(d, &xdg_wm_base_interface, 3, (void *)&xdg_wm_base_interface, bind_global));
    assert(wl_global_create(d, &wl_compositor_interface, 4, (void *)&wl_compositor_interface, bind_global));
    puts("ready");
    fflush(stdout);
    for (int i = 0; i < 60 + total*32 && !closed; ++i) {
        assert(wl_event_loop_dispatch(wl_display_get_event_loop(d), 100) >= 0);
        wl_display_flush_clients(d);
    }
    assert(answered && acknowledged && closed && checked == total);
    wl_display_destroy_clients(d);
    wl_display_destroy(d);
    return 0;
}
