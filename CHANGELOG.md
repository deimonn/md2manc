# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased](https://github.com/deimonn/md2manc/compare/0.3.0...HEAD)

### Added

- Added `--out OUTFILE` flag that can be used to specify where to write generated roff output to
- Added `--preview` flag that feeds the output to a man program after conversion for quick previewing

### Fixed

- Passing more than one input now exits with code 2 instead of 1, as documented

## [0.3.0](https://github.com/deimonn/md2manc/compare/0.2.0...0.3.0) - 2026-12-26

### Added

- Added highlighting for `#define` macro definitions in the synopsis
- Added proper highlighting for variable declarations with function pointer type

### Changed

- Project no longer requires Meson to build, only plain UNIX utilities
- Official releases are now statically linked and should not have dependencies on anything other than libc; they also now ship with **raisetrace** included
- Minor documentation touch-ups

### Fixed

- Fixed non-relative link elements in headings generating broken output; they are now stripped and generate a warning instead
- Fixed code blocks with no language tag in the synopsis being treated as C code blocks
- Fixed attempt to continue execution after an out-of-memory error during document header generation
- Fixed execution continuing after erroring when multiple input files were passed
- Fixed non-regular paragraph instructions being omitted when immediately following a heading or subheading
- Fixed additional paragraphs in unordered list items being overindented
- Fixed many cases of unnecessary blank lines and broken instructions being generated

## [0.2.0](https://github.com/deimonn/md2manc/compare/0.1.1...0.2.0) - 2026-10-12

### Added

- Added support for building and running md2manc on Windows
- Added `--title`, `--section`, `--date`, `--source` and `--volume` flags as synonyms to their short option counterparts
- Project now distributes binary archives on release

### Fixed

- Fixed long options being unusable on some systems due to reliance on non-standard behavior

## [0.1.1](https://github.com/deimonn/md2manc/compare/0.1.0...0.1.1) - 2026-09-30

### Fixed

- Fixed option `-t` not being recognized

## [0.1.0](https://github.com/deimonn/md2manc/releases/tag/0.1.0) - 2026-09-29

- Initial release
