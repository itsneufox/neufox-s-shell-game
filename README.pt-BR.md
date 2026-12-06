# Shell Game for open.mp

[English](README.md) | Português (Brasil)

[![open.mp](https://img.shields.io/badge/open.mp-✔-green.svg)](https://www.open.mp/)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Uma include reutilizável de jogo dos copinhos (shell game) para gamemodes open.mp, usando o Streamer do Incognito.

**[Leia a documentação na wiki](https://github.com/itsneufox/neufox-s-shell-game/wiki)**

## Funcionalidades

- Criação de mesas em tempo de execução
- Níveis ilimitados, com velocidade e número de movimentos aumentando
- Um jogador ativo por mesa por padrão
- Multiplayer opcional na mesma mesa, com objetos privados por sessão
- Conchas animadas, fintas visíveis, sons, textdraws e dicas do crupiê
- Identidade da bolinha e permutação das conchas controladas pelo servidor
- Nenhum objeto de bolinha durante o embaralhamento ou a escolha
- Suporte embutido ao dinheiro do GTA e callbacks para economia personalizada

## Requisitos

- open.mp
- Plugin Streamer e `streamer.inc` da mesma versão
- Pawn 3.10.11 ou um compilador compatível

## Instalação

Com o sampctl:

```bash
sampctl install itsneufox/neufox-s-shell-game
```

Ou copie o `shellgame.inc` para a pasta de includes do seu compilador.

Em seguida, inclua depois do open.mp e do Streamer:

```pawn
#include <open.mp>
#include <streamer>
#include <shellgame>
```

## Uso

Criação de mesas, configuração, controles, callbacks, economias personalizadas e notas sobre multiplayer estão na wiki:

- [Página inicial da wiki](https://github.com/itsneufox/neufox-s-shell-game/wiki)
- [Referência da API](https://github.com/itsneufox/neufox-s-shell-game/wiki/API-Reference)
- [Solução de problemas](https://github.com/itsneufox/neufox-s-shell-game/wiki/Troubleshooting)

## Licença

Este projeto está licenciado sob a Licença MIT. Veja [LICENSE](LICENSE).
