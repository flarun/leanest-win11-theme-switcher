# Contributing

Keep changes small and keep the executable small.

1. Create a branch from `main`.
2. Use a Conventional Commit message, such as `fix: avoid matching flags in paths`.
3. Run `make` when the MinGW-w64 cross compiler is available.
4. Open a pull request. CI must pass before squash merge.

Do not add a runtime, framework, timer, thread, network call, or DLL import. Large structs
must remain static. The executable limit is 32 KB and idle working set is limited to 2 MB.
