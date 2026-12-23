#include <math.h>
#include <ziran_value.h>

static int whole_pixels(zx_value value) {
  if (!zxv_is_number(value)) {
    return 0;
  }
  double amount = zxv_as_number(value);
  return amount >= -2147483648.0 && amount <= 2147483647.0 && floor(amount) == amount;
}

static zx_value ask(zx_value request) {
  zx_value accepted = zxv_call1(zxv_service("scroll"), request);
  return zxv_boolean(zxv_equal(accepted, zxv_string("true")));
}

zx_value scroll_by(zx_value pixels, zx_value element) {
  if (!whole_pixels(pixels)) {
    return zxv_boolean(0);
  }

  zx_value request;
  if (zxv_equal(element, zxv_undefined())) {
    request = zxv_to_string(pixels);
  } else {
    if (!zxv_is_string(element) || zxv_length(element) == 0) {
      return zxv_boolean(0);
    }
    zx_value fields = zxv_array();
    zxv_set(fields, zxv_number(0), element);
    zxv_set(fields, zxv_number(1), pixels);
    request = zxv_json_stringify(fields);
  }
  return ask(request);
}

static zx_value go(zx_value element, zx_value x, zx_value y, int gliding) {
  if (!zxv_is_string(element) || zxv_length(element) == 0 ||
      !(zxv_equal(x, zxv_null()) || whole_pixels(x)) ||
      !(zxv_equal(y, zxv_null()) || whole_pixels(y))) {
    return zxv_boolean(0);
  }
  zx_value fields = zxv_array();
  zxv_set(fields, zxv_number(0), element);
  zxv_set(fields, zxv_number(1), x);
  zxv_set(fields, zxv_number(2), y);
  if (gliding) {
    zxv_set(fields, zxv_number(3), zxv_boolean(1));
  }
  return ask(zxv_json_stringify(fields));
}

zx_value scroll_to(zx_value element, zx_value x, zx_value y) {
  return go(element, x, y, 0);
}

zx_value glide_to(zx_value element, zx_value x, zx_value y) {
  return go(element, x, y, 1);
}
