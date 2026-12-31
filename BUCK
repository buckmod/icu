load(":sources.bzl", "COMMON", "I18N")

http_archive(
    name = "source",
    urls = ["https://github.com/unicode-org/icu/releases/download/release-79.1/icu4c-79.1-sources.tgz"],
    sha256 = "06fa63ecb521048f8082f12ad988f6b678d90cbd88aafce24cbc94902b191d99",
    strip_prefix = "icu",
    type = "tar.gz",
    sub_targets = {
        "common": ["source/common/" + f for f in COMMON],
        "i18n": ["source/i18n/" + f for f in I18N],
        "common_api": ["source/common/unicode"],
        "i18n_api": ["source/i18n/unicode"],
        "common_root": ["source/common"],
        "i18n_root": ["source/i18n"],
        "data": ["source/data/in/icudt79l.dat"],
        "breaks": ["source/test/testdata/GraphemeBreakTest.txt"],
    },
    visibility = ["//tests:"],
)

# The upstream distribution ships the little-endian data image.
cxx_genrule(
    name = "embed",
    out = "libicudata.a",
    cmd = """
        set -eu
        obj="$BUCK_SCRATCH_PATH/data.o"
        $(cc) $(cppflags) $(cflags) -x assembler -c -o "$obj" - <<EOF
.section .rodata
.balign 16
.globl icudt79_dat
.type icudt79_dat, %object
icudt79_dat:
.incbin "$(location :source[data])"
.size icudt79_dat, . - icudt79_dat
.section .note.GNU-stack,"",%progbits
EOF
        $(ar) rcs "$OUT" "$obj"
    """,
)

prebuilt_cxx_library(
    name = "data",
    static_lib = ":embed",
    static_pic_lib = ":embed",
    preferred_linkage = "static",
    visibility = ["PUBLIC"],
)

[
    prebuilt_cxx_library(
        name = part + "_headers",
        header_only = True,
        header_dirs = [":source[{}_root]".format(part)],
    )
    for part in ["common", "i18n"]
]

cxx_library(
    name = "uc",
    srcs = [":source[common]"],
    preprocessor_flags = ["-DU_COMMON_IMPLEMENTATION"],
    header_namespace = "",
    exported_headers = {"unicode": ":source[common_api]"},
    deps = [":common_headers", ":data"],
    exported_linker_flags = ["-ldl", "-pthread"],
    soname = "libicuuc.so.79",
    visibility = ["PUBLIC"],
)

cxx_library(
    name = "i18n",
    srcs = [":source[i18n]"],
    preprocessor_flags = ["-DU_I18N_IMPLEMENTATION"],
    header_namespace = "",
    exported_headers = {"unicode": ":source[i18n_api]"},
    deps = [":common_headers", ":i18n_headers"],
    exported_deps = [":uc"],
    linker_flags = ["-Wl,-rpath,$ORIGIN"],
    soname = "libicui18n.so.79",
    visibility = ["PUBLIC"],
)
