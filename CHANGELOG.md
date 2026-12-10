# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project follows [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Fixed
- Parse command-line flags as complete arguments instead of matching text anywhere in the command line.
- Create the Windows theme registry key and both theme values when they are missing.
- Validate the registry value type and size before treating it as the current theme.
