# BeeBEEP — Configuração

BeeBEEP possui **3 arquivos de configuração** com hierarquia clara:

| Arquivo | Escopo | Caminho típico |
|---------|--------|-----------------|
| `beebeep.rc` | Administrador (todas as contas da máquina) | ao lado do executável |
| `beebeep.ini` | Usuário (preferências pessoais) | `DataFolderPath/beebeep.ini` |
| `beehosts.ini` | Lista de hosts permitidos | ao lado do executável |

## 1. Resolução de Path de Dados

Prioridade (decrescente):
1. `DataFolderPath` (em `beebeep.rc`) — força o caminho absoluto.
2. `SaveDataInUserApplicationFolder=true` → `<APP_DATA>/beebeep-data/`
3. `SaveDataInDocumentsFolder=true` → `<USER>/Documents/beebeep-data/`
4. Padrão: `~/.config/MarcoMastroddiSW/beebeep-data/` (Linux),
   `%APPDATA%\MarcoMastroddiSW\beebeep-data` (Windows).

Sufixos opcionais no caminho:
- `AddAccountNameToDataFolder=true` — adiciona nome da conta.
- `AddNicknameToDataFolder=true` — adiciona nickname.

## 2. beebeep.rc — Opções do Administrador

Valores aplicados a **todos os usuários da máquina**. Sobrescreve defaults
do programa. Usuário ainda pode personalizar via `beebeep.ini`, exceto se
a opção RC aparecer também no grupo correspondente.

> **Importante (5.8.4+)**: a maioria das opções do `beebeep.ini` pode ser
> escrita no `beebeep.rc` antecedendo o grupo. Exemplo:
> ```ini
> [Gui]
> ChatAutoSave=false
> ```

### 2.1 Grupo `[BeeBEEP]` (principais)

| Opção | Default | Descrição |
|-------|---------|-----------|
| `EnableSaveData` | true | Persiste dados ao sair |
| `UseConfigurationFileIni` | true | Lê/salva em .ini em vez do registry do SO |
| `BroadcastOnlyToHostsIni` | false | Usa só IPs de `beehosts.ini` |
| `BroadcastPort` | 36475 | Porta UDP de descoberta |
| `DefaultListenerPort` | 6475 | Porta TCP de chat |
| `DefaultFileTransferPort` | 6476 | Porta TCP de transferência |
| `AllowMultipleInstances` | false | Múltiplas instâncias |
| `UseMulticastDns` | true(macOS)/false | mDNS ZeroConf |
| `UseHive` | true | Protocolo HIVE |
| `UseIpv6` | false | IPv6 |
| `UseOnlyMulticast` | false | Só multicast, sem broadcast |
| `MulticastGroupAddress` | "" | Multicast group custom |
| `DisableFileTransfer` | false | Desliga transferência de arquivos |
| `DisableFileSharing` | false | Desliga share |
| `DisableDesktopSharing` | false | Desliga share desktop |
| `DisableSendMessage` | false | Modo read-only |
| `DisableVoiceMessages` | false | Desliga voz |
| `DisablePrivateChats` | false | Desliga chats privados |
| `DisableCreateMessage` | false | Desliga broadcast sem grupo |
| `DisableMenuSettings` | false | Esconde menu settings |
| `StartMinimized` | false | Inicia minimizado |
| `UseEasyConnection` | false | Sessão padrão (sem prompt senha/nick) |
| `UseClassroomConfiguration` | false | Habilita file+desktop sharing |
| `PreventMultipleConnectionsFromSingleHostAddress` | true | Bloqueia dupla conexão por IP |
| `CheckUserConnectedFromDatagramIp` | true | Verifica IP do datagrama |
| `SkipLocalHardwareAddresses` | "" | MACs a ignorar |
| `AllowOnlyHostAddressesFromHostsIni` | false | ACL via beehosts.ini |
| `AllowedFileExtensionsInFileTransfer` | "" | Extensões permitidas |
| `PreferredSubnets` | "" | Subnets explícitas |
| `Signature` | "" | Senha de rede compartilhada |
| `DelayConnectionAtStartup` | 3000 ms | Atraso inicial |
| `UserRecognitionMethod` | 0 | Método de reconhecimento |
| `DisableEncryptedConnections` | false | Desliga cripto |
| `AllowNotEncryptedConnectionsAlso` | false | Aceita texto puro |
| `AllowEncryptedConnectionsAlso` | false | Aceita cifrado mesmo com cripto off |
| `ConnectionKeyExchangeMethod` | 0 | 0=auto, 1=só ECDH K-283 |
| `UseOnlyTextEmoticons` | false | Sem painel de emoticons |
| `ClearCacheAfterDays` | 96 | Limpeza de cache |
| `RemovePartiallyDownloadedFilesAfterDays` | 5 | Limpa parciais |
| `UseCompactDataSaving` | true | Não salva sys messages triviais |
| `DisableConnectionSocketDataCompression` | false | Desliga zlib |
| `UseUserFullName` | false | Mostra nome+sobrenome |
| `UseHostnameForDefaultUsername` | false | Username = hostname |
| `AppendHostNameToUserName` | false | Anexa hostname |
| `UseKeepAliveOptionInSocket` | false | KeepAlive TCP |
| `DisableSendFolder` | false | Bloqueia envio de pastas |
| `EnableReceivingHelpMessages` | false | Aceita help requests |

### 2.2 Obsoletos
- `TrustNickname`, `TrustSystemAccount` (de `[Groups]`) — substituído por `UserRecognitionMethod`.
- `ParseBroadcastAddresses*` — substituído por `PreferredSubnets`.
- `ShowHomeAsDefaultPage`, `AlwaysOpenNewFloatingChat`, `FileTransferIsEnabled`,
  `HideMainToolbar`, etc — migrados ou removidos (ver `BEEBEEP-HELP.txt`).

## 3. beebeep.ini — Preferências do Usuário

### 3.1 Grupo `[Version]`

Preenchido automaticamente; não editar.

| Chave | Conteúdo |
|-------|----------|
| `Program` | `BeeBEEP 5.9.1 (b1584, p95)` |
| `Proto` | 95 |
| `Settings` | 18 |
| `DataStream` | versão do stream serializado |
| `BeeBang` | timestamp 1º launch |

### 3.2 Grupo `[Chat]`

Aparência e comportamento do chat:

- `Font`, `FontColor`, `BackgroundColor`, `DefaultTextColor`, `SystemTextColor`
- `CompactMessage`, `ShowMessageTimestamp`, `UseMessageTimestampWithAP`
- `BeepOnNewMessageArrived`, `DisableBeepInUserStatusBusy`,
  `EnableBeepInActiveWindow`
- `UseHtmlTags` (default true), `UseClickableLinks` (default true)
- `MessageHistorySize` — recall via CTRL+↑/↓
- `ShowEmoticons`, `MaxMessagesToShow` (default 800)
- `UseColoredUserNames`, `DefaultUserNameColor` (#000)
- `ActiveWindowOpacityLevel=100`, `InactiveWindowOpacityLevel=85`
- `CloseOnSendingMessage` — 0=nada, 1=minimize, 2=close
- `EnableVisualNotificationsInChatWindow`
- `UseKeyReturnToSendMessage`
- `DisableTabInEditBox`

### 3.3 Grupo `[User]`

- `LocalColor`, `LocalLastStatus` (0..3), `LocalLastStatusDescription`
- `AutoAwayStatus`, `UserAwayTimeout` (minutos)
- `AskNicknameAtStartup`, `AskPasswordAtStartup`, `UseDefaultPassword`
- `SaveUsers`, `MaxStatusInList`
- `StatusList`, `PresetMessages` — listas salvas
- `RefusedChats` — chats recusados
- `RecognitionMethod` — override local (default vem do RC)
- `RemoveInactiveUsers=true`, `MaxDaysOfUserInactivity=31`

### 3.4 Grupo `[VCard]`

`NickName`, `FirstName`, `LastName`, `Birthday`, `Email`, `Photo`, `Phone`, `Info`

`Photo` é armazenado como base64 PNG/JPG.

### 3.5 Grupo `[Gui]`

Mais de 60 opções. Principais:

- `MainBarIconSize`, `AvatarIconSize`, `EmoticonSizeIn*`
- `Language`, `LocalePath`, `PluginPath`, `LogPath`
- `DownloadDirectory`, `ChatSaveDirectory`
- `ChatAutoSave`, `TickIntervalChatAutoSave=61`
- `ChatMaxLineSaved=3000`
- `ChatSaveUnsentMessages=true`, `ChatSaveFileTransfers=true`,
  `ChatSaveSystemMessages=false`
- `MinimizeInTray` (obs.), `CloseMinimizeInTray=true`
- `KeyEscapeMinimizeInTray=true`
- `StayOnTop`, `LoadOnTrayAtStartup`, `ShowMinimizedAtStartup`
- `ShowNotificationOnTray`, `ShowChatMessageOnTray`, `TextSizeInChatMessagePreviewOnTray=40`
- `ShowFileTransferCompletedOnTray=true`
- `UseDarkStyle`, `*BackgroundColor` (home, user list, chat list, group list, etc.)
- `UseNativeDialogs`, `UsePreviewFileDialog`
- `EnableMaximizeButton=false`, `ResetWindowGeometryAtStartup`
- `ShowUsersInWorkgroups=false`, `ShowOnlyOnlineUsers`
- `RaiseOnNewMessageArrived`, `RaiseOnNewFileTransfer=true`
- `OpenChatWhenSendNewMessage=true`
- `IconSourcePath`, `EmoticonSourcePath` — temas custom
- `CreateTextCodeAsFile`, `CreateTextCodeAsTemporaryFile`, `CreateTextCodeFileSuffix=txt`

### 3.6 Grupo `[Tools]`

- `LogToFile`, `MaxLogLines`
- `UseSpellChecker`, `UseWordCompleter`, `DictionaryPath`
- `SearchForNewVersionAtStartup`, `PostUsageStatistics`, `Uuid`

### 3.7 Grupo `[Misc]`

- `TickIntervalCheckIdle=10`, `TickIntervalCheckNetwork=7`
- `TickIntervalBroadcasting=0` (desativado)
- `ListenerPort` — última usada
- `ConnectionActivityTimeout_ms=30000`
- `MessageNotReceivedTimeout_ms=7000`
- `WritingTimeout=3000`
- `SystemTrayMessageTimeout=2000`
- `ConnectionTimeout=5000`
- `UseLowDelayOptionOnSocket=false`
- `DelayConnectionAtStartup=3000`
- `SendOfflineMessagesToDefaultChat=false`
- `ClearCacheAfterDays=96`
- `RemovePartiallyDownloadedFilesAfterDays=5`
- `DelayContactUsers_ms=9000`

### 3.8 Grupo `[Network]`

- `BroadcastAddresses` (auto), `LocalHostAddressForced`, `LocalSubnetForced`
- `UserPathList`, `Workgroups`
- `AcceptConnectionsOnlyFromWorkgroups`
- `UseMulticastDns` — override local
- `AutoSearchUsersWhenListIsEmpty` (obs.)
- `DisableSystemProxyForConnections=false`
- `UseDefaultMulticastGroupAddress=true`
- `BroadcastToOfflineUsers=false`
- `BroadcastToLocalSubnet=false`
- `IpMulticastTtl=1`

### 3.9 Grupo `[FileShare]`

- `EnableFileTransfer=true`, `EnableFileSharing=false` (override por RC)
- `UseShareBox=false`, `ShareBoxPath`
- `MaxSimultaneousDownloads`, `MaxQueuedDownloads`, `MaxSharedFiles=4096`
- `FileTransferConfirmTimeout=30000`, `FileTransferBufferSize=65456`
- `ConfirmOnDownloadFile`
- `DownloadInUserFolder=false`
- `OnExistingFileAction` — 0..4 (GenerateNew, Skip, Overwrite, OverwriteOlder, OverwriteDiffSize)
- `KeepModificationDateOnFileTransferred`

### 3.10 Grupo `[ShareDesktop]`

- `Enable=true`, `CaptureScreenInterval=2100`
- `FitToScreen=true`, `ImageType=png`, `ImageQuality=60` (60 p/ jpg, 100 p/ png)

### 3.11 Grupo `[VoiceMessage]`

- `MaxDuration=100` (segundos)
- `UseVoicePlayer=true`

## 4. beebeep.ini vs beebeep.rc (precedência)

O `beebeep.rc` é lido primeiro e atua como **defaults administrativos**. Em
seguida o `beebeep.ini` é lido e tem prioridade sobre tudo — exceto para
chaves que o administrador fixou explicitamente no RC.

> Opções que afetam segurança e estão no RC **não devem ser overridable**
> pelo usuário (programa as trata como defaults imutáveis quando presentes).

## 5. beehosts.ini

Lista simples de hosts para broadcast ou ACL:

```ini
[Hosts]
AllowList=192.168.1.10,192.168.1.20,10.0.0.5
```

- Ativado por `BroadcastOnlyToHostsIni=true` (broadcast só para esses) ou
  `AllowOnlyHostAddressesFromHostsIni=true` (aceita conexões só desses).

## 6. Formato Sintático

- Arquivo INI padrão, codificação UTF-8 (preferível) ou Latin-1.
- Strings com pontuação (vírgula, ponto) DEVEM ser citadas:
  ```ini
  PreferredSubnets="192.168.1.255, 10.0.0.255"   # OK
  PreferredSubnets=192.168.1.255, 10.0.0.255     # ERRO
  ```
- Booleanos: `true` / `false`.
- Comentários com `#` ou `;` (no início da linha).

## 7.Backup das Configurações

`BackupFolderPath` em `beebeep.rc` define onde o BeeBEEP guarda backups
das configurações e do histórico (antes de modificações importantes).