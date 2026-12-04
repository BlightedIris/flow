#include "river_context.h"
#include <poll.h>

int get_poll_dbus(struct dbus_context *dbus) {
	 	int r = get_dbus_context(dbus);
	 	if (r != 0) {
	 		fprintf(stderr, "Something went wrong setting up the dbus context...\n");
	 		return 1;
	 	}

	 	int fd = sd_bus_get_fd(dbus->bus);
		if (fd < 0){
			fprintf(stderr, "No file descriptor acquired\n");
			return 1;
		}
	 	
		int events = sd_bus_get_events(dbus->bus);
		if (events < 0) {
			fprintf(stderr, "No events acquired\n");
			return 1;
		}			 	

		dbus->fd = fd;
		dbus->events = events;
		
	 	return 0;
}

int get_poll_wayland(struct wayland_context *wayland){
  	int wl_fd = wl_display_get_fd(wayland->display);
  	if (wl_fd < 0) {
  		fprintf(stderr, "Failed to acquire wayland fd...\n");
  		return 1;
  	}
  	int events = POLLIN | POLLOUT | POLLERR | POLLHUP | POLLNVAL;

		wayland->fd = wl_fd;
		wayland->events = events;

		return 0;
}

int main(int argc, char *argv[])
{     
		static struct wayland_context wl_ctx = {0};
		static struct river_context rv_ctx = {0};
    static struct dbus_context db_ctx = {0};
		
		int rv_rsp= get_river_context(&wl_ctx, &rv_ctx);
		if (rv_rsp != 0){
	    wl_display_disconnect(wl_ctx.display);
			return 1;
		}
		printf("Allocating db_ctx\n");
		int db_rsp = get_poll_dbus(&db_ctx);
		int wl_rsp = get_poll_wayland(&wl_ctx);
    if (db_rsp == 1 || wl_rsp == 1) {
	    wl_display_disconnect(wl_ctx.display);
			sd_bus_flush_close_unref(db_ctx.bus);
    	return 1;
    }
		printf("Entering polling loop\n");
    while (1) {
			while (wl_display_prepare_read(wl_ctx.display) != 0) {
			    wl_display_dispatch_pending(wl_ctx.display);
			}			
			struct pollfd fds[2];
    	fds[0].fd = db_ctx.fd;
    	fds[0].events = db_ctx.events;

    	fds[1].fd = wl_ctx.fd;
    	fds[1].events = wl_ctx.events;
    	int result = poll(fds, 2, -1);
    	if (result < 0) {
        wl_display_cancel_read(wl_ctx.display);
        if (errno == EINTR)
            continue;
        perror("poll");
        break;
	    }

			if (fds[0].revents & POLLIN) {
				printf("Processing D-Bus event\n");
	    	while(sd_bus_process(db_ctx.bus, NULL)>0);
			}


			if (fds[1].revents & POLLIN) {
				printf("Processing Wayland/river event\n");
				wl_display_read_events(wl_ctx.display);
				wl_display_dispatch_pending(wl_ctx.display);
			} else {
        wl_display_cancel_read(wl_ctx.display);
	    }
    }
    
		zriver_seat_status_v1_destroy(rv_ctx.river_seat);
		sd_bus_slot_unref(db_ctx.slot);
		sd_bus_flush_close_unref(db_ctx.bus);
    wl_display_disconnect(wl_ctx.display);
    return 0;
}
