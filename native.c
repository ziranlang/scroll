#include "zx/runtime.h"
#include <math.h>

static int equals(ZxValue value, const char *text) {
  if (value.type != ZX_STRING) {
    return 0;
  }
  size_t i = 0;
  for (; text[i]; i++) {
    if (i >= value.heap->length || value.heap->text[i] != (unsigned char)text[i]) {
      return 0;
    }
  }
  return i == value.heap->length;
}

static ZxValue scroll_by(ZxRuntime *r, ZxValue self, const ZxValue *args,
                         size_t count) {
  (void)self;
  if (count != 2 || args[1].type != ZX_FUNCTION) {
    zx_error("scroll.scrollBy requires pixels and a provider");
  }
  ZxValue pixels = args[0];
  if (pixels.type != ZX_NUMBER ||
      !(pixels.number >= -2147483648.0 && pixels.number <= 2147483647.0) ||
      floor(pixels.number) != pixels.number) {
    return zx_boolean(0);
  }
  ZxValue held[] = {args[1], zx_text(r, pixels), zx_void()};
  ZxRoots root = {.parent = r->roots, .values = held, .count = 3};
  r->roots = &root;
  held[2] = zx_call(r, held[0], &held[1], 1);
  ZxValue out = zx_boolean(equals(held[2], "true"));
  r->roots = root.parent;
  return out;
}

void zx_scroll_register(ZxRuntime *r, void *host) {
  (void)host;
  zx_register_native(r, "scroll.scrollBy", scroll_by);
}
