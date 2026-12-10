#include "../host/services.h"
#include "zx/json.h"
#include "zx/ui.h"
#include <math.h>
#include <limits.h>
#include <stdlib.h>

static ZxValue scroll(ZxRuntime *r, void *state, ZxValue request) {
  (void)state;
  ZxValue number = zx_json_parse(r, request, 1);
  /* Safe parsing returns {ok,value,error}; malformed requests never scroll. */
  ZxValue ok = zx_get(r, number, zx_utf8(r, "ok"));
  ZxValue value = zx_get(r, number, zx_utf8(r, "value"));
  ZxValue id = zx_void();
  if (zx_truth(ok) && value.type == ZX_ARRAY && value.heap->length == 2) {
    id = value.heap->items[0];
    value = value.heap->items[1];
    if (id.type != ZX_STRING || !id.heap->length) {
      return zx_utf8(r, "false");
    }
  }
  int valid = zx_truth(ok) && value.type == ZX_NUMBER && isfinite(value.number) &&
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
  zx_register_service(r, "scroll", scroll, NULL, NULL);
}
