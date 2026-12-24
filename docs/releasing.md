# Publishing a release

Pushing a version tag publishes the game for Linux and Windows. GitHub does all
the work; this page explains what happens and how to start it.

## What happens

```mermaid
flowchart LR
  tag[Tag v2.0.0] --> linux[Linux: build, test, package]
  tag --> windows[Windows: build, test, package]
  tag --> lint[Format and lint]
  linux --> downloads[Downloads: make the files]
  windows --> downloads
  downloads --> publish[Publish]
  lint --> publish
  publish --> page[Release page]
```

- All jobs except **Publish** are the ones that run for every pull request.
  `release.yml` calls `ci.yml`, so there is one set of build steps, and the
  files of a release are made and tried long before it.
- If any of them fails, nothing is published.
- **Publish** only signs and uploads those files. It stops if the tag and the
  version of the game differ. The text about downloading comes from
  `.github/release-notes.md`.

## What people get

| File | Content |
|---|---|
| `chess2d-windows.exe` | The game for Windows, ready to open |
| `chess2d-linux` | The game for Linux; needs `chmod +x` once |
| `chess2d-VERSION-linux-x86_64.tar.gz` | The same program for Linux, with a guide; needs no `chmod` |
| `chess2d-VERSION-windows-amd64.zip` | The same program for Windows, with a guide |
| `LICENSES.txt` | The licences of the game and its libraries |
| `SHA256SUMS.txt` | Checksums, to notice a damaged download |

The first two names have no version, so the links in the README always lead to the
latest release. `.github/scripts/make-downloads.sh` takes both programs out of
the archives.

Each archive holds one folder with the executable, a short `README.txt` and the
licences of the libraries. `cmake/Packaging.cmake` decides what goes in.

## Making a release

1. Raise the version in `CMakeLists.txt` in a pull request, following
   [semantic versioning](https://semver.org/). The files of the release can
   already be downloaded from its **Checks** page, as **downloads**. Try them, on a real Windows
   computer too.
2. After merging, tag that commit:

   ```bash
   git switch master
   git pull
   git tag -a v2.0.0 -m "2D Chess OpenGL 2.0.0"
   git push origin v2.0.0
   ```

3. A few minutes later, the release is on the **Releases** page. Its notes list
   the merged pull requests and can be edited.

If a check fails, fix the problem and release the next version. Do not move a tag
that people may already have downloaded.

## Checking a download

```bash
sha256sum --check --ignore-missing SHA256SUMS.txt
gh attestation verify chess2d-windows.exe --repo eslam5464/2d-chess-opengl
```

The first command shows that the file is complete. The second shows that GitHub
built it from this repository, and from which commit. It checks a signed record
called an **attestation**, and needs the [GitHub CLI](https://cli.github.com/).

For version 2.0.0 the record covers only the two archives. The single files were
taken out of them and added later, so check an archive instead.

This is not the kind of signature that Windows looks for. The Windows
program does not have one yet, so Windows warns about it. The
[code signing policy](code-signing-policy.md) describes the plan.

## Making a package yourself

```bash
cmake --preset linux-release
cmake --build --preset linux-release
(cd build/linux-release && cpack)
```
