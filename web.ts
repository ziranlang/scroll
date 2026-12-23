const whole = (value: unknown): value is number =>
  Number.isInteger(value) && Math.abs(value as number) <= 2147483647;

// Browser UI provider; no guest or core dependency on the DOM.
export function prepare() {
  return {
    call(request: string) {
      let pixels: unknown;
      let element: HTMLElement | undefined;
      try {
        pixels = JSON.parse(request);
        if (Array.isArray(pixels) && (pixels.length === 3 || pixels.length === 4)) {
          const [id, left, top, gliding] = pixels;
          const target = typeof id === "string" && document.getElementById(id);
          if (!target || ![left, top].every((side) => side === null || whole(side))) {
            return "false";
          }
          target.scrollTo({
            left: left ?? undefined,
            top: top ?? undefined,
            behavior: gliding ? "smooth" : "instant"
          });
          return "true";
        }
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
