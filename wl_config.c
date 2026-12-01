#include <stdio.h>
#include <wayland-client.h>
#include "river-control-unstable-v1.h"
#include "river-status-unstable-v1.h"
#include <string.h>
#include "river_context.h"
#include <stdlib.h>

static void
registry_handle_global(void *data, struct wl_registry *registry,
		uint32_t name, const char *interface, uint32_t version)
{
  struct wayland_context *wl_ctx = data;
  
	if (strcmp(interface, "zriver_control_v1") == 0) {
	  	wl_ctx->river.river_control = wl_registry_bind(registry, name, &zriver_control_v1_interface, version);
	  	printf("Bound zriver_control_v1\n");
	} else if (strcmp(interface, "zriver_status_manager_v1") == 0) {
		  wl_ctx->river.river_status = wl_registry_bind(registry, name, &zriver_status_manager_v1_interface, version);
		  printf("Bound zriver_status_v1\n");	
	} else if (strcmp(interface, wl_output_interface.name) == 0) {
		  wl_ctx->river.monitor = wl_registry_bind(registry, name, &wl_output_interface, version);
		  printf("Bound monitor\n");
	} else if (strcmp(interface, wl_seat_interface.name) == 0) {
		  wl_ctx->river.seat = wl_registry_bind(registry, name, &wl_seat_interface, version);
		  printf("Bound seat\n");
	}
}

static void
registry_handle_global_remove(void *data, struct wl_registry *registry,
		uint32_t name)
{
	// This space deliberately left blank
}

static void
focused_output_handle(void *data,
			       struct zriver_seat_status_v1 *zriver_seat_status_v1,
			       struct wl_output *output){
		printf("Focused_output\n");
}

static void
unfocused_output_handle(void *data,
				 struct zriver_seat_status_v1 *zriver_seat_status_v1,
				 struct wl_output *output){
	
}

static void
focused_view_handle(void *data,
			     struct zriver_seat_status_v1 *zriver_seat_status_v1,
			     const char *title){
	printf("We are in %s\n", title);
	
}

static void
mode_handle(void *data,
		     struct zriver_seat_status_v1 *zriver_seat_status_v1,
		     const char *name) {
	
}
static const struct wl_registry_listener
registry_listener = {
	.global = registry_handle_global,
	.global_remove = registry_handle_global_remove,
};

static const struct zriver_seat_status_v1_listener
seat_listener = {
  .focused_output = focused_output_handle,
  .unfocused_output = unfocused_output_handle,
  .focused_view = focused_view_handle,
  .mode = mode_handle,
};

int get_wayland_context(struct wayland_context *wl_ctx) {

		struct wl_display *display = wl_display_connect("wayland-1");    
    if (!display) {
        fprintf(stderr, "Failed to connect to Wayland display.\n");
        return 1;
    }

    fprintf(stderr, "Connection established!\n");

  	printf("Getting Registry");
  	struct wl_registry *reg = wl_display_get_registry(display);

		printf("Adding listener to Registry");
    wl_registry_add_listener(reg, &registry_listener, wl_ctx);
	  wl_display_roundtrip(display);
	  
	  printf("Getting seat status");
		struct zriver_seat_status_v1* seat_status = zriver_status_manager_v1_get_river_seat_status(wl_ctx->river.river_status, wl_ctx->river.seat);
		zriver_seat_status_v1_add_listener(seat_status, &seat_listener, wl_ctx);
		wl_display_roundtrip(display);

    wl_ctx->display = display;
    wl_ctx->registry = reg;
		
    return 0;
	}
