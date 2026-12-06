# Shell Game for open.mp

English | [Português (Brasil)](README.pt-BR.md)

[![open.mp](https://img.shields.io/badge/open.mp-✔-green.svg)](https://www.open.mp/)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

A reusable shell game include for open.mp gamemodes, powered by Incognito's Streamer.

**[Read the documentation on the wiki](https://github.com/itsneufox/neufox-s-shell-game/wiki)**

## Features

- Runtime table creation
- Unlimited levels with increasing speed and movement count
- One active player per table by default
- Optional same-table multiplayer with private session objects
- Animated shells, visible feints, sounds, textdraws, and dealer cues
- Server-authoritative ball identity and shell permutation
- No ball object during shuffling or selection
- Built-in GTA money support and custom economy callbacks

## Requirements

- open.mp
- Streamer plugin and `streamer.inc` from the same release
- Pawn 3.10.11 or a compatible compiler

## Installation

With sampctl:

```bash
sampctl install itsneufox/neufox-s-shell-game
```

Or copy `shellgame.inc` into your compiler's include path.

Then include it after open.mp and Streamer:

```pawn
#include <open.mp>
#include <streamer>
#include <shellgame>
```

## Usage

For table creation, configuration, controls, callbacks, custom economies, and multiplayer notes, continue with the wiki:

- [Wiki home](https://github.com/itsneufox/neufox-s-shell-game/wiki)
- [API reference](https://github.com/itsneufox/neufox-s-shell-game/wiki/API-Reference)
- [Troubleshooting](https://github.com/itsneufox/neufox-s-shell-game/wiki/Troubleshooting)

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE).
