import { native, service } from "ziran";

const scroll = service("scroll");
const request: (
  pixels: number,
  provider: (request: string) => string | undefined,
  element?: string
) => boolean = native("scroll.scrollBy");

// Immediate integer-pixel scroll request; rendering stays in the UI event loop.
export function scrollBy(pixels: number, element?: string): boolean {
  return request(pixels, scroll, element);
}
