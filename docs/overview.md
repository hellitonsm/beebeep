# BeeBEEP — Especificação Geral

## 1. Visão Geral

**BeeBEEP** é um mensageiro instantâneo seguro (secure LAN messenger) peer-to-peer
para redes locais (LAN). Não requer servidor central: os usuários se detectam
automaticamente na mesma subrede via broadcast UDP, multicast ou mDNS (ZeroConf),
e então estabelecem conexões TCP ponto-a ponto criptografadas.

- **Nome do programa:** BeeBEEP
- **Versão atual:** 5.9.1 (build 1584)
- **Protocolo:** v95
- **Configurações:** versão 18
- **Autor / Copyright:** Marco Mastroddi (2010-2023)
- **Licença:** GNU GPL v3
- **Website oficial:** https://www.beebeep.net/

## 2. Plataformas Suportadas

| Plataforma | Qt | Observações |
|------------|-----|-------------|
| Linux (32/64 bit) | Qt 5.15+ e Qt 6 | Depende de `libxcb-screensaver0`, `libavahi-compat-libdnssd1`, `libqt5multimedia5` |
| Windows (32/64 bit) | Qt 5.15+ e Qt 6 | Usa `user32.dll`; records no registry quando `UseConfigurationFileIni=false` |
| macOS | Qt 5.15+ e Qt 6 | Usa `ApplicationServices.framework`; mDNS incluído |
| Raspberry Pi | Qt 5.15+ | Define `BEEBEEP_FOR_RASPBERRY_PI` (sem emojis 2x) |
| Android | Qt 5.15+ | Suporte experimental (sem voice chat e share desktop) |

## 3. Requisitos de Sistema mínimos

- Qt 5.15.0 ou superior (núcleo: core, gui, widgets, network, xml, printsupport, multimedia)
- OpenSSL opcional (criptografia própria via Rijndael/ECDH também disponível)
- Hunspell 1.7.0 (corretor ortográfico embutido)
- Avahi / Bonjour (mDNS ZeroConf) - opcional
- Suporte a áudio (multimídia Qt) para mensagens de voz

## 4. Build System

- qmake / Makefile (ver `beebeep.pri`, `src/src.pro`)
- Targets: `beebeep` (executável)
- Variáveis de instalação (Linux): `PREFIX=/usr/local`, `BINDIR`, `DATADIR`, `PLUGINDIR`
- Opções de compilação (DEFINES):
  - `BEEBEEP_DISABLE_FILE_TRANSFER`
  - `BEEBEEP_DISABLE_SEND_MESSAGE`
  - `BEEBEEP_DISABLE_VIDEO_CALL`
  - `BEEBEEP_USE_WEBENGINE`
  - `BEEBEEP_USE_VOICE_CHAT`
  - `BEEBEEP_FOR_RASPBERRY_PI`
  - `BEEBEEP_DEBUG`

## 5. Recursos Principais

1. **Chat ponto-a-ponto** (privado, em grupo e broadcast para todos)
2. **Criptografia de ponta a ponta** (Rijndael/AES com troca de chave ECDH NIST K283)
3. **Descoberta automática de usuários** (broadcast UDP, multicast, mDNS)
4. **Transferência de arquivos** e compartilhamento (Share Box)
5. **Compartilhamento de desktop** (captura periódica de tela)
6. **Mensagens de voz** (gravação e player integrado)
7. **Histórico de conversas** salvo localmente
8. **VCard** com foto, nickname, e-mail, telefone, aniversário
9. **Suporte a plugins** (interface `TextMarkerInterface` com(QtPlugin))
10. **Emoticons e emojis** (com menu de recentes e Painéis)
11. **Corretor ortográfico** embutido (Hunspell)
12. **Atalhos de teclado** configuráveis
13. **Localização** (i18n) via arquivos `.qm`
14. **Theming** claro/escuro, cores customizáveis, opacidade de janelas
15. **Notificações** no system tray e visuais na janela de chat

## 6. Limites e Constantes

| Constante | Valor padrão |
|-----------|---------------|
| BroadcastPort (UDP) | 36475 |
| DefaultListenerPort (TCP chat) | 6475 |
| DefaultFileTransferPort (TCP) | 6476 |
| MulticastGroupAddress padrão | 239.255.64.75 |
| FileTransferBufferSize | 65456 bytes |
| MaxSharedFiles por usuário | 4096 |
| MaxMessagesToShow (padrão) | 800 (-1 = ilimitado) |
| ChatMaxLineSaved | 3000 |
| MessageNotReceivedTimeout_ms | 7000 |
| ConnectionActivityTimeout_ms | 30000 |
| CaptureScreenInterval (Desktop) | 2100 ms |
| ClearCacheAfterDays | 96 |
| MaxDaysOfUserInactivity | 31 |
| VoiceMessage MaxDuration | 100 s |

## 7. Documentação Complementar

- `architecture.md` — Estrutura modular do código
- `network-protocol.md` — Protocolo de rede e descoberta
- `security.md` — Criptografia, ECDH e Rijndael
- `configuration.md` — Arquivos `beebeep.rc`, `beebeep.ini` e `beehosts.ini`
- `plugins.md` — Sistema de plugins e interface `PluginInterface`
- `file-share.md` — Transferência de arquivos e ShareBox
- `share-desktop.md` — Compartilhamento de desktop remoto
- `gui-features.md` — Recursos de interface do usuário
- `changelog-summary.md` — Evolução das versões