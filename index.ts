import { glide_to, scroll_by, scroll_to } from "./client.c";

// Immediate integer-pixel scroll request; rendering stays in the UI event loop.
export function scrollBy(pixels: number, element?: string): boolean {
  return scroll_by(pixels, element) as boolean;
}

// Moves an element's contents to a place; null leaves that axis where it is.
export function scrollTo(element: string, x: number | null, y: number | null): boolean {
  return scroll_to(element, x, y) as boolean;
}

// The same in a visible motion of a quarter of a second.
export function glideTo(element: string, x: number | null, y: number | null): boolean {
  return glide_to(element, x, y) as boolean;
}
