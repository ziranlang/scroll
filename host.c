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

static int whole_pixels(ZxValue value) {
  return value.type == ZX_NUMBER && isfinite(value.number) && value.number >= INT_MIN &&
         value.number <= INT_MAX && floor(value.number) == value.number;
}

/* [element, x, y], where null leaves an axis alone. */
static int scroll_to(ZxRuntime *r, const ZxValue *fields, int gliding) {
  int place[2];
  const int *axes[2] = {NULL, NULL};
  if (fields[0].type != ZX_STRING || !fields[0].heap->length) {
    return 0;
  }
  for (int i = 0; i < 2; i++) {
    if (whole_pixels(fields[i + 1])) {
      place[i] = (int)fields[i + 1].number;
      axes[i] = &place[i];
    } else if (fields[i + 1].type != ZX_NULL) {
      return 0;
    }
  }
  char *name = zx_to_utf8(r, fields[0]);
  int accepted = gliding ? zx_ui_scroll_element_glide(r, name, axes[0], axes[1])
                         : zx_ui_scroll_element_to(r, name, axes[0], axes[1]);
  free(name);
  return accepted;
}

static ZxValue scroll(ZxRuntime *r, void *state, ZxValue request) {
  (void)state;
  /* A malformed request reads as no value and never scrolls. */
  ZiranJsonHostResult parsed = ziran_json_host_read(r, request);
  ZxValue value = parsed.value;
  ZxValue id = zx_void();
  if (!parsed.error && value.type == ZX_ARRAY &&
      (value.heap->length == 3 || value.heap->length == 4)) {
    const ZxValue *fields = value.heap->items;
    int gliding = value.heap->length == 4 && zx_truth(fields[3]);
    return zx_utf8(r, scroll_to(r, fields, gliding) ? "true" : "false");
  }
  if (!parsed.error && value.type == ZX_ARRAY && value.heap->length == 2) {
    id = value.heap->items[0];
    value = value.heap->items[1];
    if (id.type != ZX_STRING || !id.heap->length) {
      return zx_utf8(r, "false");
    }
  }
  int valid = !parsed.error && whole_pixels(value);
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
