# BeeBEEP — Compartilhamento de Desktop

## 1. Visão Geral

O Share Desktop permite que um usuário mostre sua tela aos peers conectados.
Não é controle remoto - é **view-only** com capturas periódicas e envio por
TCP. Suporte apenas em **Windows e Unix (Linux/macOS)**; não disponível em Android.

## 2. Módulos

```
src/sharedesktop/
├── ShareDesktop.cpp          # Lógica de captura e envio
├── ShareDesktop.h
├── ShareDesktopData.cpp      # Estrutura dos dados de frame
├── ShareDesktopData.h
├── ShareDesktopJob.cpp       # Job em thread p/ captura
├── ShareDesktopJob.h
├── GuiShareDesktop.cpp       # Visualização remota
├── GuiShareDesktop.h
├── GuiShareDesktop.ui
└── sharedesktop.pri          # incluye na build via qmake
```

Core-side: `CoreShareDesktop.cpp` em `src/core/`.

## 3. Fluxo

```
Apresentador                                  Visualizador
  (inicia share)
  ShareDesktopJob: a cada CaptureScreenInterval
    └─ captura QImage da tela
       └─ converte p/ JPG ou PNG com ImageQuality
       └─ envia SHARE_DESKTOP_DATA chunk
  ──────────────────────────────────────────►
                                              GuiShareDesktop mostra
                                              (FitToScreen=true redimensiona)
  ◄── SHARE_DESKTOP_REQUEST (controle) ─────  (ex.: "quero ver")
```

## 4. Configuração (Grupo `[ShareDesktop]` do `beebeep.ini`)

| Opção | Default | Descrição |
|-------|---------|-----------|
| `Enable` | true | Habilita Share Desktop local |
| `DisableDesktopSharing` (RC) | false | Desliga via admin |
| `CaptureScreenInterval` | 2100 ms | Cadência das capturas |
| `FitToScreen` | true | Ajusta ao tamanho da janela do viewer |
| `ImageType` | png | `jpg` ou `png` |
| `ImageQuality` | 60 | Qualidade JPG (100 p/ PNG) |

Recomendações:
- Rede lenta → `ImageType=jpg`, `ImageQuality=40`, `CaptureScreenInterval=3500`.
- Tela com texto nítido → `ImageType=png`, `ImageQuality=100`.

## 5. Segurança / Política

Para desativar Share Desktop em organizações sensíveis:

```ini
# beebeep.rc
DisableDesktopSharing=true
```

O usuário não poderá ativar, mesmo tendo `Enable=true` no `beebeep.ini`.

Em sala de aula, pode ser desejável deixar **apenas professor** apresentar:
- Configurar `beebeep.rc` do aluno: `DisableDesktopSharing=true`.
- Configurar `beebeep.rc` do professor: `UseClassroomConfiguration=true`
  (habilita file + desktop sharing por padrão).

## 6. Limites

- Não há áudio/som - apenas captura visual.
- Não há interação (sem cliques, sem teclado) enviada de volta.
- Resolução máxima prática é a tela do apresentador; downsampling ocorre
  no viewer conforme `FitToScreen`.
- Latência média: `CaptureScreenInterval` + tempo de envio do frame.

## 7. Integração com Screenshot

`GuiScreenShot` (`src/desktop/GuiScreenShot.cpp`) permite capturar a tela
local e enviá-la como arquivo via File Transfer (não como stream Share
Desktop). É o atalho típico para "compartilhar um print".