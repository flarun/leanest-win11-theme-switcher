# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project follows [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.1.1](https://github.com/flarun/leanest-win11-theme-switcher/compare/v0.1.0...v0.1.1) (2026-12-10)


### Bug Fixes

* harden switching and add release automation ([#1](https://github.com/flarun/leanest-win11-theme-switcher/issues/1)) ([9a1a8fb](https://github.com/flarun/leanest-win11-theme-switcher/commit/9a1a8fbd27469e20af3bc0aa606ec21bfad3d2cc))

## [Unreleased]

### Fixed
- Parse command-line flags as complete arguments instead of matching text anywhere in the command line.
- Create the Windows theme registry key and both theme values when they are missing.
- Validate the registry value type and size before treating it as the current theme.
