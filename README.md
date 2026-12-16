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

- **TypeScript**: typed client for browsers, Node.js and edge runtimes. `npm install @exponentialcms/client-typescript` from [npm](https://www.npmjs.com/package/@exponentialcms/client-typescript), source [exponentialcms-client-typescript](https://github.com/se7enxweb/exponentialcms-client-typescript).
- **Dart and Flutter**: client for Dart and Flutter apps on every Flutter platform. `dart pub add exponentialcms_client` from [pub.dev](https://pub.dev/packages/exponentialcms_client), source [exponentialcms-client-dart](https://github.com/se7enxweb/exponentialcms-client-dart).
- **PHP**: client for PHP applications. `composer require se7enxweb/exponentialcms-client-php` from [Packagist](https://packagist.org/packages/se7enxweb/exponentialcms-client-php), source [exponentialcms-client-php](https://github.com/se7enxweb/exponentialcms-client-php).
- **Python**: client for Python, also from PyQt and PyGObject applications. `pip install exponentialcms-client` from [PyPI](https://pypi.org/project/exponentialcms-client/), source [exponentialcms-client-python](https://github.com/se7enxweb/exponentialcms-client-python).
- **Swift and Objective-C**: Swift package for Linux and Apple platforms, with an Objective-C bridge and SwiftUI examples. `.package(url: "https://github.com/se7enxweb/exponentialcms-client-swift.git", from: "0.0.2")` from [Swift Package Index](https://swiftpackageindex.com/se7enxweb/exponentialcms-client-swift), source [exponentialcms-client-swift](https://github.com/se7enxweb/exponentialcms-client-swift).
- **.NET (C#)**: client for .NET 8 and .NET Standard 2.0 (.NET Framework 4.6.2+, Unity, MAUI). `dotnet add package ExponentialCMS.Client` from [NuGet](https://www.nuget.org/packages/ExponentialCMS.Client), source [exponentialcms-client-dotnet](https://github.com/se7enxweb/exponentialcms-client-dotnet).
- **PowerShell**: module on the .NET client for Windows PowerShell 5.1 and PowerShell 7. `Install-Module ExponentialCMS` from [PowerShell Gallery](https://www.powershellgallery.com/packages/ExponentialCMS), source [exponentialcms-powershell](https://github.com/se7enxweb/exponentialcms-powershell).
- **Rust**: async client on reqwest and Tokio, with an optional blocking feature ([docs.rs](https://docs.rs/exponentialcms-client/0.0.1/exponentialcms_client/)). `cargo add exponentialcms-client` from [crates.io](https://crates.io/crates/exponentialcms-client), source [exponentialcms-client-rust](https://github.com/se7enxweb/exponentialcms-client-rust).
- **Go**: client on the standard library's net/http. `go get github.com/se7enxweb/exponentialcms-client-go@v0.0.1` from [pkg.go.dev](https://pkg.go.dev/github.com/se7enxweb/exponentialcms-client-go), source [exponentialcms-client-go](https://github.com/se7enxweb/exponentialcms-client-go).
- **Kotlin and Java**: client for Android (API 24+) and the JVM (11+). `implementation("earth.exponential:exponentialcms-client:0.0.1")` from [Maven Central](https://central.sonatype.com/artifact/earth.exponential/exponentialcms-client), source [exponentialcms-client-kotlin](https://github.com/se7enxweb/exponentialcms-client-kotlin).
- **Ruby**: client for Ruby 3.1+ on Faraday 2. `gem install exponentialcms-client` from [RubyGems](https://rubygems.org/gems/exponentialcms-client), source [exponentialcms-client-ruby](https://github.com/se7enxweb/exponentialcms-client-ruby).
- **C++/Qt**: library for KDE and other Qt 5 and Qt 6 applications, built with CMake. From [GitHub releases](https://github.com/se7enxweb/exponentialcms-client-qt/releases), source [exponentialcms-client-qt](https://github.com/se7enxweb/exponentialcms-client-qt).
- **Vala/GObject**: library for GNOME applications, built with Meson. From [GitHub releases](https://github.com/se7enxweb/exponentialcms-client-vala/releases), source [exponentialcms-client-vala](https://github.com/se7enxweb/exponentialcms-client-vala).
- **Haiku** (this repo): native C++ on the Network Kit, with a HaikuPorts recipe. From [GitHub releases](https://github.com/se7enxweb/exponentialcms-client-haiku/releases), source [exponentialcms-client-haiku](https://github.com/se7enxweb/exponentialcms-client-haiku).
- **Amiga**: C89 library for AmigaOS 3.x with HTTPS through AmiSSL, also AmigaOS 4.x and MorphOS, as LHA archives. From [GitHub releases](https://github.com/se7enxweb/exponentialcms-client-amiga/releases), source [exponentialcms-client-amiga](https://github.com/se7enxweb/exponentialcms-client-amiga).
- **C++/WinRT**: header-only client for Windows 10 1809+ desktop and packaged apps, with a vcpkg port. From [GitHub releases](https://github.com/se7enxweb/exponentialcms-client-cppwinrt/releases), source [exponentialcms-client-cppwinrt](https://github.com/se7enxweb/exponentialcms-client-cppwinrt).
- **C for Windows**: WinHTTP client from Windows 7 SP1 to 11, with a legacy build for Windows 2000 to Vista. From [GitHub releases](https://github.com/se7enxweb/exponentialcms-client-win32/releases), source [exponentialcms-client-win32](https://github.com/se7enxweb/exponentialcms-client-win32).
- **C for DOS**: client for 32-bit DOS with DJGPP and Watt-32, TLS through Mbed TLS. From [GitHub releases](https://github.com/se7enxweb/exponentialcms-client-dos/releases), source [exponentialcms-client-dos](https://github.com/se7enxweb/exponentialcms-client-dos).
- **Flutter example**: a reader app built on the Dart client, source [exponentialcms-example-flutter](https://github.com/se7enxweb/exponentialcms-example-flutter).

## Versions

The first version is 0.0.1 (`VERSION`). A version is a tag `v<version>` on `main`; a published version is never
changed or replaced.

## Licensing

MIT OR LGPL-2.1-or-later OR GPL-2.0-or-later, at your choice. See [LICENSING.md](LICENSING.md).
