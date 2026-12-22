#ifdef __EMSCRIPTEN__
#include "platform/web/service.h"
#else
#include "../host/services.h"
#endif
#include "../json/host.h"
#include "zx/ui.h"
#include <math.h>
#include <limits.h>
#include <stdlib.h>

static ZxValue scroll(ZxRuntime *r, void *state, ZxValue request) {
  (void)state;
  /* A malformed request reads as no value and never scrolls. */
  ZiranJsonHostResult parsed = ziran_json_host_read(r, request);
  ZxValue value = parsed.value;
  ZxValue id = zx_void();
  if (!parsed.error && value.type == ZX_ARRAY && value.heap->length == 2) {
    id = value.heap->items[0];
    value = value.heap->items[1];
    if (id.type != ZX_STRING || !id.heap->length) {
      return zx_utf8(r, "false");
    }
  }
  int valid = !parsed.error && value.type == ZX_NUMBER && isfinite(value.number) &&
              value.number >= INT_MIN && value.number <= INT_MAX &&
              floor(value.number) == value.number;
  int accepted = 0;
  if (valid && id.type == ZX_STRING) {
    char *name = zx_to_utf8(r, id);
    accepted = zx_ui_scroll_element_by(r, name, (int)value.number);
    free(name);
  } else if (valid) {
    accepted = zx_ui_scroll_by(r, (int)value.number);
  }
  return zx_utf8(r, accepted ? "true" : "false");
}

void zx_scroll_prepare(ZxRuntime *r, void *platform) {
  (void)platform;
#ifdef __EMSCRIPTEN__
  (void)r;
  zx_web_register_value_service("scroll", scroll, NULL, NULL);
#else
  zx_register_service(r, "scroll", scroll, NULL, NULL);
#endif
}
