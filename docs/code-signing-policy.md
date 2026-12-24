# Code signing policy

**The Windows program is not signed yet.** This page says how it will be signed,
and who is responsible.

## Who signs

The project plans to apply to the [SignPath Foundation](https://signpath.org/),
which signs open source programs for free. If it accepts the project, this will
apply to the releases it signs:

> Free code signing provided by [SignPath.io](https://signpath.io/), certificate
> by [SignPath Foundation](https://signpath.org/)

Windows will then name SignPath Foundation as the publisher.

## What gets signed

Only `chess2d.exe`, built by GitHub from this repository for a version tag. Files
built on somebody's own computer are never signed.

## Roles

| Role | Who |
|---|---|
| Author: may change the code | [eslam5464](https://github.com/eslam5464) |
| Reviewer: checks changes from other people | [eslam5464](https://github.com/eslam5464) |
| Approver: allows each release to be signed | [eslam5464](https://github.com/eslam5464) |

## Privacy

This program will not transfer any information to other networked systems unless
specifically requested by the user or the person installing or operating it. The
game has no online features and stores no data about the player.

## Removing the game

There is no installer. Delete the downloaded file or folder.
