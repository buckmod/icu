# buckmod/icu

ICU4C provides Unicode processing, internationalization and locale data.
Use `icu//:uc` for the common API or `icu//:i18n` for collation, regular
expressions and formatting. Both include their required data. `icu//:data`
is the static data archive.

The build embeds the release's little-endian data image in an ELF object.
Regenerate the two lists in `sources.bzl` from `source/common/sources.txt`
and `source/i18n/sources.txt` when updating ICU. Match the data file, symbol
and SONAMEs to the ICU major version. Tests compare ICU's character
boundaries with the upstream GraphemeBreakTest corpus and exercise collation
and regular expressions.

## Use the port

Add the exact release to your project's `deps` and use the selected target
in a Buck2 dependency list.

```python
deps = {"icu": "buckmod/icu@79.1.0.2"}
```

Buck2 downloads the [upstream sources](https://github.com/unicode-org/icu/releases/download/release-79.1/icu4c-79.1-sources.tgz) and checks the
SHA-256 in `BUCK`. The consuming workspace provides the C/C++ and genrule
toolchains. Use a native little-endian Linux x86-64 or AArch64 host with
a recent Clang or GCC and GNU binutils.

When packaging shared libraries, keep `libicui18n.so.79` and
`libicuuc.so.79` in the same directory. The loader uses `$ORIGIN`
to find `libicuuc.so.79` even when `--as-needed` removes it
from the executable's direct dependencies.

## Verify

Install DotSlash. The standalone workspace uses the compiler under
`/usr/bin`. The consumer test checks public targets and the ELF dependencies
of static and shared links in a separate workspace.

```sh
./buck2 mod check
for compiler in clang gcc; do
    ./buck2 test //tests: -c cxx.compiler=$compiler
    tests/consumer.sh "$compiler"
done
```
