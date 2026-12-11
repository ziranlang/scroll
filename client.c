#include <math.h>
#include <ziran_value.h>

zx_value scroll_by(zx_value pixels, zx_value element) {
  if (!zxv_is_number(pixels)) {
    return zxv_boolean(0);
  }
  double amount = zxv_as_number(pixels);
  if (!(amount >= -2147483648.0 && amount <= 2147483647.0) || floor(amount) != amount) {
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
  zx_value accepted = zxv_call1(zxv_service("scroll"), request);
  return zxv_boolean(zxv_equal(accepted, zxv_string("true")));
}
