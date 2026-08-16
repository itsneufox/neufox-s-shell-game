# Shell Game for open.mp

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

Copy `shellgame.inc` into your compiler's include path, then include it after open.mp and Streamer:

```pawn
#include <open.mp>
#include <streamer>
#include <shellgame>
```

For table creation, configuration, controls, callbacks, custom economies, and multiplayer notes, continue with the [wiki](https://github.com/itsneufox/neufox-s-shell-game/wiki).

## Documentation

- [Wiki home](https://github.com/itsneufox/neufox-s-shell-game/wiki)
- [API reference](https://github.com/itsneufox/neufox-s-shell-game/wiki/API-Reference)
- [Troubleshooting](https://github.com/itsneufox/neufox-s-shell-game/wiki/Troubleshooting)

## License

See [LICENSE](LICENSE).
