# Changelog

## 0.0.1

- Added: The native Haiku client of the content REST API `/api/content/v1`, generated from the kernel's core contract
  (OpenAPI 3.1, schema da5fb4df49c5) by `scripts/generate.py`: a C++17 library on the Network Kit (`BHttpSession`)
  and `BJson`, with a class per object schema and a blocking method of `Exponential::Client` per operation.
- Added: ExpReader, a small BApplication that lists the children of a location in a window.
- Added: A HaikuPorts recipe in `haikuports/dev-libs/exponentialcms_client/`, ready to be submitted to HaikuPorts.
- Added: CI validates the contract, checks that the generated client is current and cross-compiles the library and
  the app for Haiku R1/beta5 x86_64 with Haiku's cross-compiler image; the Contract workflow regenerates the client
  from the kernel's current contract and opens a pull request.
