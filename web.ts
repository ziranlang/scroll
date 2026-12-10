// Browser UI provider; no guest or core dependency on the DOM.
export function prepare() {
  return {
    call(request: string) {
      let pixels: unknown;
      let element: HTMLElement | undefined;
      try {
        pixels = JSON.parse(request);
        if (Array.isArray(pixels) && pixels.length === 2) {
          const [id, amount] = pixels;
          if (typeof id !== "string" || !id) {
            return "false";
          }
          element = document.getElementById(id) ?? undefined;
          if (!element) {
            return "false";
          }
          pixels = amount;
        }
      } catch {
        return "false";
      }
      if (
        typeof pixels !== "number" ||
        !Number.isInteger(pixels) ||
        pixels < -2147483648 ||
        pixels > 2147483647
      ) {
        return "false";
      }
      (element ?? window).scrollBy({ top: pixels, behavior: "instant" });
      return "true";
    },
    dispose() {}
  };
}
