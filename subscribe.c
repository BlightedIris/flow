#include "river_context.h"
#include <stdlib.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

int name_owner_changed(sd_bus_message *m, void *userdata, sd_bus_error *ret_error) {
   printf("Name owner changed!\n"); 
}

static const struct subscription subscriptions[] = {
  {
   .event_name = "NameOwnerChanged",
   .interface = "org.freedesktop.DBus",
   .sender = "org.freedesktop.DBus",
   .path = "/org/freedesktop/DBus",
   .callback = name_owner_changed   
  }
};

size_t count = ARRAY_SIZE(subscriptions);

int subscribe(struct dbus_context *dbus_context) {
    dbus_context->subscriptions = calloc(count,sizeof(sd_bus_slot *));
    if (!dbus_context->subscriptions)
        return -ENOMEM;    
    int r;
    for (int i = 0; i < count; i++){
      printf("Subscribing to: %s\n", subscriptions[i].event_name);
      sd_bus_slot *p = NULL;
      dbus_context->subscriptions[i] = p;
      r = sd_bus_match_signal(
        dbus_context->bus,
        &dbus_context->subscriptions[i],
        dbus_context->interface,
        subscriptions[i].path,
        subscriptions[i].interface,
        subscriptions[i].event_name,
        subscriptions[i].callback,
        dbus_context
      );

      if (r<0) {
        fprintf(stderr, "Failed to subscribe\n");
        return r;
      }
    }
    return r;
}
