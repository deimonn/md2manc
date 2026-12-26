# md2manc

[![Build Status](https://img.shields.io/github/actions/workflow/status/deimonn/md2manc/build.yml?branch=master&event=push)](https://github.com/deimonn/md2manc/actions/workflows/build.yml?query=event%3Apush+branch%3Amaster)
[![Test Coverage](https://img.shields.io/coverallsCoverage/github/deimonn/md2manc?branch=master)](https://coveralls.io/github/deimonn/md2manc)
[![Latest Release](https://img.shields.io/github/v/release/deimonn/md2manc?include_prereleases)](https://github.com/deimonn/md2manc/releases)

`md2manc` is yet another tool joining the "markdown to manpage converter" club. Unlike many such other tools, however:

- `md2manc` is pretty plain and portable.

- `md2manc` seeks to keep the source markdown suitable for translation to HTML too, rather than locking the entire document to man page generation only. To this end:

  - `md2manc` actually bothers to highlight C code blocks in the synopsis instead of treating them the same as any other literal block.

  - `md2manc` also supports highlighting for command usage syntax, so the synopsis in section 1 man pages can also be a code block.

  - `md2manc` strips relative links, so a hypothetical HTML website can still link to elsewhere within it without cluttering the man page.

See [**md2manc**(1)](docs/md2manc.1.md) for details.

## Building

### Prerequisites

- UNIX shell
- C99 compiler
- Make
- Python 3
- [md4c](https://github.com/mity/md4c) ≥0.5
- (Optional) [raisetrace](https://github.com/deimonn/raisetrace) ≥0.2
  - Used for stack tracing on fault; pass `RAISETRACE=0` to Make to omit

### Procedure

Build with `make`, install with `make install`, run tests with `make check`.

The default configuration is a release build. To build for debugging, try:

```Shell
make CFLAGS="-g -O0"
```

Configuration must be done by overriding values as per above. Environment variables are ignored. All options, their default values, and their explanations can be found at the top of the [Makefile](Makefile).

## Contributing

Contributions are welcome. The code here follows the [Linux kernel coding style](https://kernel.org/doc/html/latest/process/coding-style.html) but with 4-space indentation, disregarding the **Conditional Compilation** section, and disregarding that which is only applicable inside the kernel.

Code format is partially enforced using GNU indent through a script that prints out a diff when changes are necessary. Run it via `make format` (ensure you have `indent` installed).

Beyond that, if you wish to contribute changes to the project, just ensure it builds cleanly with `CFLAGS="-Wall -Wextra -Wpedantic -Wvla -Wno-parentheses"` and that all tests are passing.

## Future directions

Feature-wise, the program is complete. New additions and changes are likely to be in the form of optimizations, correctness changes or minor conveniences only.

However, there may be bugs or undesirable quirks, specially as the project currently lacks decent test coverage. Thus it'll remain in version 0._x_ until there's high certainty that the program is in good shape.

The following TO-DO items remain to be completed before 1.0:

- [ ] ≥90% test coverage
- [ ] Make Synopsis section detection stricter
- [ ] Implement warning suppression
- [ ] Color diagnostics
