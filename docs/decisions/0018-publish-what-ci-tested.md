# 0018: Publish the packages that CI built and tested

- Status: accepted
- Date: 2026-12-24

## Context

Every version tag should publish an executable for Linux and one for Windows. CI
already builds and tests both for every pull request.

## Options

1. **A separate release workflow** with its own build steps.
2. **One set of build steps.** CI also makes the packages, and the release
   workflow calls CI and then publishes them.
3. **Installers**, such as an AppImage and a Windows setup program.

## Decision

Option 2. With option 1 the two sets of steps slowly drift apart, and a mistake in
the release steps shows up only on release day. Installers are more to build and
test, and gain little for a single file of about 2 MB.

The Linux package is built on Ubuntu 22.04. A program runs only on systems whose C
library (glibc) is as new as the one it was built with, so an older system reaches
more people.

## Consequences

- Every pull request is a trial run of the release: CI unpacks both packages and
  starts the game from them. The packages can also be downloaded and tried.
- Both build systems have a fixed version, so a package changes only when we do.
- The release also offers each program as a single file with a fixed name. That
  allows a direct link, and most players need nothing else from the archive.
- Only the publishing job may write to the repository.
- Linux needs glibc 2.35 or newer to be safe: Ubuntu 22.04, Debian 12, Fedora 36.
- Ubuntu 22.04 gets free updates until April 2027. When GitHub stops offering it,
  the package has to move to a newer system.
- The Windows program is not signed, so Windows shows a warning.
