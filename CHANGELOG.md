# Changelog

## [Unreleased]

- `scrollTo(element, x, y)` moves an element's contents to a place, sideways too.
- Scroll the Ziran view in the browser too, by element or page.
- Read and write service JSON with the raw `ziran/json` host codec instead of
  the runner's JavaScript `JSON`. Malformed requests fail as before; a reply
  value with no JSON form is now a named error rather than silently omitted.

- Pin `host 48b66f11`.
