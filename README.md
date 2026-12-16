# exponentialcms-client-haiku

The native [Haiku](https://www.haiku-os.org) client of the [Exponential](https://github.com/se7enxweb/exponential)
content REST API (`/api/content/v1`): a C++17 library on Haiku's own kits, the Network Kit's `BHttpSession` for HTTP
and `BJson` (JSON into a `BMessage`) for the answers. No Qt, no curl, no third-party JSON library.

It is generated from the kernel's headless contract: the OpenAPI 3.1 document every installation serves at
`/api/openapi.json` and the kernel keeps as `share/api/exponential-core.openapi.json` (copied to `schema/`, with its
source commit and schema hash in `schema/SOURCE.json`). `scripts/generate.py` writes `src/ExpModels.{h,cpp}` (a class
with `FromMessage()` per object schema) and `src/ExpClient.{h,cpp}` (a method of `Exponential::Client` per
operation). CI fails when the committed client differs from what the contract generates, and the Contract workflow
takes the kernel's current contract every day and opens a pull request.

- The headless guide: [The headless contract](https://github.com/se7enxweb/exponential/blob/main/doc/eng-us/headless/headless-contract.md)
- On eZpedia: [Exponential headless](https://ezpedia.exponential.earth/en/exp/headless)

## Install

From source, on Haiku R1/beta5 or newer (x86_64; on the 32-bit gcc2 hybrid, in `setarch x86`):

```bash
pkgman install cmake ninja haiku_devel
git clone https://github.com/se7enxweb/exponentialcms-client-haiku.git && cd exponentialcms-client-haiku
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build
cmake --install build --prefix /boot/home/config/non-packaged
```

This installs `libexponentialcms_client.so`, the headers in `include/exponential/`, a pkg-config file
(`exponentialcms-client`), a CMake package (`find_package(ExponentialClient)`, target
`Exponential::exponentialcms_client`) and the example app `ExpReader`.

As a Haiku package: [haikuports/dev-libs/exponentialcms_client/](haikuports/dev-libs/exponentialcms_client/) is a
[HaikuPorts](https://github.com/haikuports/haikuports) recipe; copy it into a HaikuPorts tree and build it with
`haikuporter exponentialcms_client` until it is part of HaikuPorts.

## Getting started

```cpp
#include <ExpClient.h>

// In a thread of your own: every method blocks until the answer is read.
Exponential::Client client("https://www.example.com");
client.SetApiKey(getenv("EXPONENTIAL_API_KEY"));    // optional: anonymous requests read the public contract

Exponential::Version version;
if (client.GetVersion(version) == B_OK && version.kernel)
    printf("kernel %s\n", version.kernel->String());

Exponential::ContentPage page;
Exponential::ListChildrenQuery query;
query.limit = 10;
if (client.ListChildren(2, page, query) == B_OK) {
    for (const auto& item : page.items)
        printf("%s\n", item->name ? item->name->String() : "");
} else
    fprintf(stderr, "%s\n", client.LastError().String());

if (client.ServedSchemaHash() != Exponential::SCHEMA_HASH)
    fprintf(stderr, "the site serves another contract: regenerate\n");
```

Link with `-lexponentialcms_client -lbe` (or `pkg-config --libs exponentialcms-client`). A field is a
`std::optional<>` (`BString`, `int64`, `double`, `bool`), a `std::shared_ptr<>` to another class, a `std::vector<>` of
them or a `BStringList`; fields the generator has no plain C++ type for (one of several types, free objects) are a
`BMessage`, and every object keeps the whole answer as `raw`. `LastStatus()` and `LastError()` say what went wrong.

The library links the Network Kit's HTTP code statically (`libnetservices2.a`, which Haiku ships as a static
library), so applications need nothing else than the system's `libbe`, `libbnetapi` and `libnetwork`.

## The example app

`example/ExpReader.cpp` is a BApplication with one BWindow that lists the children of a location, read in a thread
of its own and posted to the window:

```bash
build/ExpReader                                     # https://doc.exponential.earth, location 2
build/ExpReader https://www.example.com 42
```

## Your own classes

This client covers the kernel's core contract: the operations and value types every installation has. For your
site's own content classes, generate from its document: save `https://www.example.com/api/openapi.json` and run
`python3 scripts/generate.py site.openapi.json src`.

## Built and checked

CI validates the contract and the generated client, and cross-compiles the library and ExpReader for Haiku R1/beta5
x86_64 on Linux with Haiku's own cross-compiler image (`ghcr.io/haiku/cross-compiler`). Nothing in CI runs Haiku.

## Other clients

The same contract, generated for other platforms. The contract itself is described in the
[headless guides](https://github.com/se7enxweb/exponential/tree/main/doc/eng-us/headless) and on
[eZpedia](https://ezpedia.exponential.earth/en/exp/headless).

- TypeScript: [@exponentialcms/client-typescript](https://www.npmjs.com/package/@exponentialcms/client-typescript) on npm
- Dart and Flutter: [exponentialcms_client](https://pub.dev/packages/exponentialcms_client) on pub.dev
- PHP: [se7enxweb/exponentialcms-client-php](https://packagist.org/packages/se7enxweb/exponentialcms-client-php) on Packagist
- Python: [exponentialcms-client](https://pypi.org/project/exponentialcms-client/) on PyPI
- Ruby: [exponentialcms-client](https://rubygems.org/gems/exponentialcms-client) on RubyGems
- Rust: [exponentialcms-client](https://crates.io/crates/exponentialcms-client) on crates.io
- Go: [exponentialcms-client-go](https://pkg.go.dev/github.com/se7enxweb/exponentialcms-client-go)
- .NET (C#): [ExponentialCMS.Client](https://www.nuget.org/packages/ExponentialCMS.Client) on NuGet
- PowerShell: [ExponentialCMS](https://www.powershellgallery.com/packages/ExponentialCMS) on the PowerShell Gallery, built on the .NET client
- Kotlin and Java (Android, JVM): [earth.exponential:exponentialcms-client](https://central.sonatype.com/artifact/earth.exponential/exponentialcms-client) on Maven Central
- Swift and Objective-C: [exponentialcms-client-swift](https://swiftpackageindex.com/se7enxweb/exponentialcms-client-swift) for Swift Package Manager
- C++/Qt (KDE): [exponentialcms-client-qt](https://github.com/se7enxweb/exponentialcms-client-qt)
- Vala/GObject (GNOME): [exponentialcms-client-vala](https://github.com/se7enxweb/exponentialcms-client-vala)
- C++/WinRT (Windows 10 and 11): [exponentialcms-client-cppwinrt](https://github.com/se7enxweb/exponentialcms-client-cppwinrt)
- C for Windows (WinHTTP; Windows 2000 to 11): [exponentialcms-client-win32](https://github.com/se7enxweb/exponentialcms-client-win32)
- C for 32-bit DOS (DJGPP, Watt-32): [exponentialcms-client-dos](https://github.com/se7enxweb/exponentialcms-client-dos)
- Amiga: [exponentialcms-client-amiga](https://github.com/se7enxweb/exponentialcms-client-amiga), AmigaOS 3.x, 4.x and MorphOS
- A Flutter reader app built on the Dart client: [exponentialcms-example-flutter](https://github.com/se7enxweb/exponentialcms-example-flutter)

## Versions

The first version is 0.0.1 (`VERSION`). A version is a tag `v<version>` on `main`; a published version is never
changed or replaced.

## Licensing

MIT OR LGPL-2.1-or-later OR GPL-2.0-or-later, at your choice. See [LICENSING.md](LICENSING.md).
