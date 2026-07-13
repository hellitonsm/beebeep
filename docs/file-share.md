# BeeBEEP — Transferência de Arquivos e Compartilhamento

## 1. Visão Geral

Três modos de operação de arquivos, ortogonais:

1. **File Transfer** — envio pontual de arquivo (chat privado/grupo).
2. **File Sharing** — pasta compartilhada persistente ("Share Box").
3. **Share Desktop** — captura periódica de tela (não é arquivo, ver
   `share-desktop.md`).

Todos usam a mesma porta TCP `DefaultFileTransferPort` (6476) e protocolo
próprio descrito em `src/core/FileTransfer.cpp` e arquivos associados.

## 2. File Transfer (envio pontual)

### 2.1 Fluxo

```
Remetente                               Destinatário
  ─── FILE_TRANSFER_REQUEST ────►
                                  GuiFileTransfer: confirma? (ConfirmOnDownloadFile)
  ◄── FILE_TRANSFER_ACK ──────────
  ─── FILE_TRANSFER_DATA (chunks) ─►  (Buffer = 65456 bytes)
  ◄── FILE_TRANSFER_ACK (final) ───
```

Multiplexação: até `MaxSimultaneousDownloads` conexões paralelas; além disso,
fila de tamanho `MaxQueuedDownloads`.

### 2.2 Classes envolvidas

- `FileInfo` (`FileInfo.h`) — Metadados (nome, tamanho, hash, caminho).
- `FileTransfer` / `FileTransferPeer` — Orquestração da transferência.
- `FileTransferDownload` — lado receptor.
- `FileTransferUpload` — lado remetente.
- `CoreFileTransfer.cpp` — coordenadas e sinais entre core e GUI.
- `GuiFileTransfer` — janela com progresso, fila, cancelar, retry.

### 2.3 Opções

| Opção | Default | Descrição |
|-------|---------|-----------|
| `EnableFileTransfer` | true | Liga transferência |
| `DisableFileTransfer` (RC) | false | Desliga (override) |
| `DisableFileSharing` (RC) | false | Desliga share (override) |
| `DisableSendFolder` | false | Bloqueia envio de pastas |
| `AllowedFileExtensionsInFileTransfer` | "" | Whitelist de extensões |
| `MaxSimultaneousDownloads` | - | Default do programa |
| `MaxQueuedDownloads` | - | Default do programa |
| `FileTransferConfirmTimeout` | 30000 ms | Espera confirmação |
| `FileTransferBufferSize` | 65456 bytes | Tamanho do chunk |
| `ConfirmOnDownloadFile` | - | Pede confirmação antes de salvar |
| `DownloadInUserFolder` | false | Subpasta por usuário |
| `OnExistingFileAction` | 0 | 0 novo nome, 1 skip, 2 over, 3 se velho, 4 se tamanho≠ |
| `KeepModificationDateOnFileTransferred` | - | Mantém mtime |

### 2.4 GUI relevante

- `GuiFileTransfer` — progresso por arquivo; cancelar; salvar como.
- `GuiFileInfoItem` — linha na lista; checkboxes.
- `GuiScreenShot` — captura → temp PNG → envio direto via File Transfer.
- `GuiCreateTextFile` — escreve texto vira `.txt` (ou `CreateTextCodeFileSuffix`)
  e envia como arquivo (`CreateTextCodeAsFile=false` default).

## 3. File Sharing (Share Box)

### 3.1 Conceito

A "Share Box" é uma pasta do usuário local exposta para os demais peers,
que podem listar e baixar individualmente. Não há sincronização — é view remota.

### 3.2 Configuração

| Opção | Default | Descrição |
|-------|---------|-----------|
| `EnableFileSharing` | false | Habilita share |
| `UseShareBox` | false | Mostra o Share Box |
| `ShareBoxPath` | "" | Caminho da pasta compartilhada |
| `MaxSharedFiles` | 4096 | Limite de arquivos listáveis |

> `DisableFileSharing=true` no `beebeep.rc` desliga share mesmo que o usuário
> habilitou no `beebeep.ini`.

### 3.3 Classes

- `FileShare` (`FileShare.h`) — Estrutura do tree de arquivos do usuário.
- `BuildFileShareList`, `BuildFileList` — Jobs de varredura assíncrona do fs.
- `GuiShareBox` — GUI principal (22 KB, com tree local + árbol remota).
- `GuiShareLocal` — gerencia arquivos da pasta local.
- `GuiShareNetwork` — explora Share Box de peers.
- `GuiShareBoxFileInfoItem` / `GuiShareBoxFileInfoList` — visual.

### 3.4 Fluxo

```
Local user                          Remote peer A
  habilita ShareBoxPath=/home/...
  BuildFileShareList roda em thread
  ▼
  mensagem SHARE_LIST enviada
                                      ShibShareNetwork GUI atualizada
                                      Usuário seleciona arquivos
  ◄── FILE_TRANSFER_REQUEST ──────── (mesmo protocolo de File Transfer)
```

## 4. Considerações de Segurança

- A whit de extensões (`AllowedFileExtensionsInFileTransfer=png,jpg,doc`)
  limita o que pode trafegar.
- `AllowOnlyHostAddressesFromHostsIni=true` restringe origem.
- Em ambientes de sala de aula / laboratório, use:
  ```ini
  # beebeep.rc
  DisableFileSharing=true             # bloqueia compartilhar persistente
  AllowedFileExtensionsInFileTransfer="pdf,doc,docx,png,jpg"
  DisableSendFolder=true
  ```

## 5. Comportamento per-Platform

- Linux/macOS: resolves caminhos ABSOLUTOS da pasta pessoal.
- Windows: usa separador `\`, mantém drive (`C:\...`).
- Pastas grandes: lista mostra apenas `MaxSharedFiles` (4096). Beyond, alerta
  no log e corte do tree.

## 6. Limpeza Automática

- `ClearCacheAfterDays=96` — limpa os temas em cache.
- `RemovePartiallyDownloadedFilesAfterDays=5` — arquivos `.part` antigos são
  removidos na próxima inicialização.

## 7. Downloads Recentes / Histórico

- File transfers são registrados como `ChatMessage` do tipo System ou FileTransfer.
- `ChatSaveFileTransfers=true` (default) persiste no histórico.
- `RaiseOnNewFileTransfer=true` traz janela ao topo ao chegar um novo.