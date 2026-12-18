# Changelog

## Unreleased

- Added: The HaikuPorts recipe of 0.0.3 (`haikuports/dev-libs/exponentialcms_client/`), with the checksum of the tag
  archive v0.0.3.

## 0.0.3

- Added: The write operations of the kernel's core contract (schema `32822b8b68a6`). 0.0.2 generated only its GET
  operations: the generator skipped every operation whose method was not GET, so the drafts, versions, locks,
  locations, translations, approval, scheduling, preview token, upload and focal point operations that change content
  were missing. Every operation is generated now: GET, POST, PUT, PATCH and DELETE.
- Added: A write operation takes its request body as JSON text, `const char* body` after the path parameters (`NULL`
  where the contract makes the body optional), sent as is with `Content-Type: application/json`. The answer is read
  like a GET answer into the generated class; a problem answer (`application/problem+json`) is an error with
  `LastStatus()` and `LastError()`, as before.
- Added: `Client::Send(method, path, query, body, result)`, the request every operation goes through: it sets the
  method on the `BHttpRequest` and the body with `SetRequestBody()`. `Call()` is a GET through it, unchanged.
- Added: The HaikuPorts recipe of 0.0.2 (`haikuports/dev-libs/exponentialcms_client/`), with the checksum of the tag
  archive v0.0.2.

## 0.0.2

- Updated: The client is generated from the kernel's core contract `share/api/exponential-core.openapi.json`
  (schema `32822b8b68a6`, published by se7enxweb/exponential since `d867300022`, before `da5fb4df49c5`), the read API with the editorial, media and access feature sets. The scripts take
  `CONTRACT=core|extended` (default core).
- Added: The operations of the editorial, media and access feature sets: drafts, versions, diff, locks, locations,
  translations, approval, scheduling, preview tokens, uploads, image aliases and focal points, access checks.
- Updated: `GET /resolve` takes `urlAlias`; `path` is deprecated and still accepted.
- Updated: `Content` is one object schema instead of an `allOf`, every cacheable GET takes `If-None-Match`, and eztags
  fields carry `<field>_tags`.
- Updated: The generated methods of `Exponential::Client` name their model and query types in full
  (`Exponential::AccessCapabilities`): several operations of the contract share their name with the type they answer.
- Updated: CI checks the newest HaikuPorts recipe while the version being prepared has none yet; the 0.0.2 recipe
  follows the tag v0.0.2, whose archive checksum it carries.

## 0.0.1

- Added: The native Haiku client of the content REST API `/api/content/v1`, generated from the kernel's core contract
  (OpenAPI 3.1, schema da5fb4df49c5) by `scripts/generate.py`: a C++17 library on the Network Kit (`BHttpSession`)
  and `BJson`, with a class per object schema and a blocking method of `Exponential::Client` per operation.
- Added: ExpReader, a small BApplication that lists the children of a location in a window.
- Added: A HaikuPorts recipe in `haikuports/dev-libs/exponentialcms_client/`, ready to be submitted to HaikuPorts.
- Added: CI validates the contract, checks that the generated client is current and cross-compiles the library and
  the app for Haiku R1/beta5 x86_64 with Haiku's cross-compiler image; the Contract workflow regenerates the client
  from the kernel's current contract and opens a pull request.
