import { scroll_by } from "./client.c";

// Immediate integer-pixel scroll request; rendering stays in the UI event loop.
export function scrollBy(pixels: number, element?: string): boolean {
  return scroll_by(pixels, element) as boolean;
}
