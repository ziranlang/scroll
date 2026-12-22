# Document scrolling

`scrollBy(pixels)` requests an immediate signed 32-bit integer-pixel scroll of
the application document. It returns false for invalid input or an unavailable
UI host, and true when the host accepts the request, including at a scroll limit.
The host clamps its document offset; a page without a Ziran view uses immediate
window scrolling. Call it during a UI event or frame callback so the host refreshes
after dispatch, without a nested native render.

Pass an element ID as the optional second argument to scroll that element
instead: `scrollBy(pixels, "habit-drop-list")`. Missing elements return false.

`scrollTo("photo-row", x, y)` moves an element's contents to a place on either
axis. `null` leaves an axis where it is; the host keeps the place within its limits.

The portable C99 client calls the `scroll` host service on native,
Android and web. Native and Android providers require an application view.
Programs that do not import it carry no scrolling provider or UI dependency.
