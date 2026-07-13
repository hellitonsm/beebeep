# BeeBEEP — Arquitetura do Código

## 1. Organização em Módulos (qmake)

O projeto é estruturado como um conjunto de submódulos `.pri` incluídos por
`src/src.pro`. Cada módulo é uma unidade funcional coesa.

```
src/
├── Interfaces.h          # Plugins: PluginInterface, TextMarkerInterface
├── core/                 # Núcleo lógico (independente de GUI)
├── desktop/              # Janela principal, diálogos e entry-point (Main.cpp)
├── gui/                  # Componentes reutilizáveis de GUI
├── ecdh/                 # Implementação ECDH (Diffie-Hellman elíptico)
├── hunspell/             # Corretor ortográfico embutido
├── mdns/                 # mDNS ZeroConf (apenas macOS)
├── override/             # Overrides de classes Qt
├── qxt/                  # LibQxt (system tray avançado, screensaver)
├── sharedesktop/         # Compartilhamento de desktop
├── utils/                # Utilitários: BeeUtils, SpellChecker, Updater, GAnalytics
├── voicechat/           # (opcional via BEEBEEP_USE_VOICE_CHAT) voz em tempo real
├── videocall/           # (desativado por padrão) chamada de vídeo
├── emoticons/ emojis/    # Recursos gráficos
└── images/               # Ícones e logos
```

## 2. Módulo `core/` (Núcleo)

Camada de lógica de negócio, **sem dependência direta de widgets Qt**. Esta
separação permite compilar o core isoladamente para testes headless.

### 2.1 Gestão de Conexões

- `NetworkManager` (`NetworkManager.cpp`, `NetworkManager.h`) — Detecta interfaces
  locais, monta lista de endereços de broadcast e subnet, força IP/subnet.
- `Broadcaster` — Envia datagramas UDP de descoberta periódica.
- `Listener` — Aceita conexões TCP entrantes.
- `Connection` / `ConnectionSocket` — Abstração sobre `QTcpSocket` com
  serialização, compressão zlib opcional, KeepAlive e LowDelay.
- `FirewallManager` (+ `_win.cpp`) — Abre portas no firewall do Windows.
- `NetworkAddress`, `NetworkEntry` — Estruturas de endereçamento.

### 2.2 Núcleo da Aplicação

- `Core` (`Core.h`, `Core.cpp`) — Singleton central. Acessa todos os managers.
  Orquestra o ciclo: conectar → descobrir usuários → estabelecer chats → transferências.
  Subdividido por responsabilidades em arquivos `Core*.cpp`:
  - `CoreConnection.cpp` — handshake, login, logout
  - `CoreUser.cpp` — gestão de `User`, `UserRecord`, `VCard`
  - `CoreChat.cpp` — envio/recebimento de mensagens e chats (privado/grupo)
  - `CoreFileTransfer.cpp` — transferências e Share Box
  - `CoreShareDesktop.cpp` — captura e envio de tela
  - `CoreVideoCall.cpp` — stubs de chamada de vídeo
  - `CoreVoiceChat.cpp` — stubs de voz em tempo real
  - `CoreParser.cpp` — parser de mensagens e protocolo
  - `CoreDispatcher.cpp` — roteamento de eventos

### 2.3 Dados de Domínio

- `User`, `UserList`, `UserManager`, `UserRecord`, `UserStatusRecord` — Modelo de usuários.
- `Group` — Grupos de chat criados pelo usuário.
- `Chat`, `ChatManager`, `ChatMessage`, `ChatMessageData`, `ChatRecord` — Conversas.
- `Message`, `MessageManager`, `MessageRecord` — Mensagens independentes de chat.
- `HistoryManager`, `HistoryMessage`, `SaveChatList`, `BuildSavedChatList` — Persistência.
- `FileInfo`, `FileShare`, `FileTransfer`, `FileTransferPeer`, `FileTransferDownload`,
  `FileTransferUpload`, `BuildFileShareList`, `BuildFileList` — Arquivos e compartilhamento.

### 2.4 Criptografia

- `Rijndael.cpp/.h` — Implementação própria do AES (57 KB).
- `ECDH.cpp/.h` (`src/ecdh/`) — Troca de chaves com curva NIST K283 (128 bit).
- `Protocol.cpp/.h` — Serialização/compactação das mensagens (78 KB - maior arquivo).
- `Random.h` — Geração de números aleatórios.

### 2.5 Gestão Auxiliar

- `Settings` (`Settings.h` 82 KB, `Settings.cpp` 113 KB) — Toda configuração.
  Persistida em `beebeep.ini` (por usuário) ou `beebeep.rc` (administrador).
- `TickManager` — Timers de varredura (idle, broadcast, network).
- `Log` — Sistema de log (arquivo opcional).
- `PluginManager` — Carregamento dinâmico de plugins Qt.
- `Hive` — Protocolo HIVE: peers trocam listas de usuários conectados.

## 3. Módulo `desktop/` (Janela Principal e Entry-Point)

- `Main.cpp` — `int main()` instancia `BeeApplication` e abre `GuiMain`.
- `BeeApplication` (+ `_mac.cpp`, `_win.cpp`) — `QApplication` customizado,
  tratamento de evento close-to-tray, integrações por plataforma.
- `GuiMain` (`GuiMain.cpp` 207 KB, `GuiMain.h` 13 KB) — Janela principal:
  - Toolbars e dock widgets (usuários, chats, grupos, salvos, share box).
  - Action manager, shortcuts, menus.
  - Coordena `GuiChat`, `GuiFloatingChat`, `GuiFileSharing`, `GuiFileTransfer`,
    `GuiShareBox`, `GuiScreenShot`, `GuiShareDesktop`, `GuiCreateGroup`,
    `GuiCreateMessage`, `GuiNetwork`, `GuiNetworkTest`, `GuiLog`, `GuiPluginManager`,
    `GuiLanguage`, `GuiVCard`, `GuiEditVCard`, `GuiWorkgroups`, `GuiShortcut`, etc.

## 4. Módulo `gui/` (Componentes Reutilizáveis)

Não contém janelas de topo, mas serviços compartilhados:

- `AudioManager` — Reproduz `beep.wav` e mensagens de voz.
- `EmoticonManager`, `Emojis` — Catálogo de emoticons/emojis (65 KB).
- `Avatar`, `IconManager`, `GuiIconProvider` — Avatares e ícones.
- `ColorManager` — Paleta (claro/escuro) e cores de usuário.
- `ImageOptimizer` — Compressão antes do envio.
- `Screenshot` — Captura de tela do usuário local.
- `ShortcutManager` — Atalhos configuráveis.
- `Spell...` via `utils/SpellChecker*.cpp`.

## 5. Módulo `utils/` (Utilitários)

- `BeeUtils` — Funções utilitárias (36 KB).
- `HttpDownloader` — Download HTTP para update e imagens externas.
- `Updater` — Verificação de novas versões no site beebeep.net.
- `GAnalytics` — Envio anônimo de estatística de uso (UA-57878696-4).
- `SpellChecker`, `SpellCheckerHighlighter` — Integra Hunspell ao QTextEdit.

## 6. Módulo `sharedesktop/`

- `ShareDesktop`, `ShareDesktopData`, `ShareDesktopJob` — captura periódica
  (`CaptureScreenInterval`), compressão para jpg/png e envio em chunks.
- `GuiShareDesktop` — visualização remota do desktop dos outros usuários.

## 7. Sistema de Plugins

Veja `plugins.md` para detalhes. Diretório `plugins/` contém exemplos:
- `lifegame`, `tetrisgame` — Jogos como plugins.
- `numbertextmarker`, `rainbowtextmarker`, `regularboldtextmarker` —
  Implementações de `TextMarkerInterface` que transformam texto no chat.

Plugins são carregados dinamicamente por `PluginManager` em runtime.

## 8. Fluxo de Inicialização Típico

```
Main.cpp
  └── new BeeApplication
        └── carrega Settings (beebeep.ini + beebeep.rc)
        └── inicializa Core (singleton)
        │     ├── cria Listener (TCP 6475)
        │     ├── cria Broadcaster (UDP 36475)
        │     └── opcional: mDNS / Multicast
        └── mostra GuiMain
              └── Core::connectToNetwork()
                    ├── handshake → ECDH → AES por par
                    ├── troca de VCard e UserRecord
                    └── ChatManager popula lista de chats
```

## 9. Fluxo de Mensagem (Envio)

```
GuiChat::sendMessage(text)
  → Core::sendMessageToChat(chatId, text)
    → Protocol::createChatMessage(...)
    → Rijndael::encrypt(...) com chave da conexão (par)
    → ConnectionSocket::send(...)
      → QTcpSocket::write
        ──── rede LAN ────► peer
                   peer: ConnectionSocket::onReadyRead
                     → Protocol::parse(...)
                     → Core::onChatMessageReceived
                     → ChatManager::addMessage
                     → GuiChat::refresh
```

## 10. Separação de Camadas

| Camada | Caminho | Permite Qt Widgets? |
|--------|---------|-----------------------|
| Domínio | `core/User.*`, `core/Chat.*`, `core/FileShare.*` | Não |
| Protocolo | `core/Protocol.*`, `core/Connection.*`, `core/Rijndael.*` | Não |
| Aplicação | `core/Core.*`, `core/*Manager.*` | Não (sinais Qt apenas) |
| Presentation | `desktop/Gui*` | Sim |
| Componentes | `gui/*` | Sim |

A comunicação Application→Presentation é feita via sinais Qt (não inclui widgets).
A camada `desktop/` é a única que conhece `QMainWindow`, `QDialog`, etc.

## 11. Convenções de Código

- Headers de copyright GPL em todos os arquivos.
- Namespaces: classes globais no namespace padrão (sem namespace); `Bee::`
  às vezes usado.
- Classes prefixadas com `Bee` em casos específicos (`BeeApplication`, `BeeUtils`).
- Use `Settings::instance().<option>()` para acessar configurações.
- Classes Manager são singletons (ex.: `Core::instance()`, `Settings::instance()`).
- Sinais Qt nomeados como `userAdded`, `chatMessageReceived`, etc.
- Arquivos `.ui` (Qt Designer) acompanham quase todo `Gui*.cpp`.