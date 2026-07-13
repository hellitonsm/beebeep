# BeeBEEP — Segurança e Criptografia

## 1. Visão Geral

BeeBEEP cifra **todas as conexões ponto a ponto** entre peers. Não há
criptografia end-to-end no sentido literal de mensagens group, mas cada TCP
socket entre dois BeeBEEPs é uma conexão segura (`ConnectionSocket` com AES).

## 2. Camadas de Criptografia

1. **Troca de chaves: ECDH** sobre a curva NIST K-283 (128 bit de segurança).
   Implementação própria em `src/ecdh/ECDH.cpp` (26 KB).
2. **Cifra simétrica: AES/Rijndael** com chave derivada da troca ECDH.
   Implementação própria em `src/core/Rijndael.cpp` (57 KB).
3. **Compressão (opcional)** zlib antes da cifra, ativada por padrão
   (`DisableConnectionSocketDataCompression=false`).

## 3. Handshake de Conexão

```
A                                            B
  ◄─ random nonce A, chave pública ECDH A ─►
  ── random nonce B, chave pública ECDH B ─►
       │                              │
       └─ Deriva chave secreta    Deriva chave secreta
          (ECDH(K-283))           (igual via DH)
                ▼
          AES key para este socket
                ▼
          Toda mensagem subsequente é cifrada
```

Opções que afetam o handshake (`beebeep.rc`):

| Opção | Default | Efeito |
|-------|---------|--------|
| `DisableEncryptedConnections` | false | Desliga toda criptografia. **Perigoso.** |
| `AllowNotEncryptedConnectionsAlso` | false | Aceita conexões em texto puro (fallback). |
| `AllowEncryptedConnectionsAlso` | false | Aceita criptografadas mesmo se eu desliguei. |
| `ConnectionKeyExchangeMethod` | 0 (auto) | 1 = força ECDH K-283. |

Mesmo em rede onde `DisableEncryptedConnections=true` em todos, é necessário
configurar *todos* os peers igualmente.

## 4. Senha de Rede (`Signature`)

A opção `Signature=<string>` em `beebeep.rc` deriva uma senha de rede
**compartilhada**: todos os BeeBEEPs com a mesma signature se conectam entre si;
peers com signature diferente não completam o handshake.

A autenticação completa é: `auth = signature + encrypted_password`.

## 5. Detalhes do ECDH

- Curva: **NIST K-283** (Koblitz sobre GF(2^283)).
- Comprimento de chave pública: ~283 bits ≈ 36 bytes.
- Segurança equivalente: 128 bit (nível AES-128).
- Implementação não depende de OpenSSL — toda em C++ puro (`src/ecdh/`).

## 6. Detalhes do Rijndael

`Rijndael.cpp` implementa AES puro (sem dependência externa). Cifra todos os
payloads TCP depois do handshake.

## 7. Ameaças NÃO Cobertos

BeeBEEP **não oferece**:
- Criptografia end-to-end para chats em grupo (a rede passa por múltiplos sockets).
- Deniação por MITM com certificado (depende da confiança da LAN física).
- Perfect forward secrecy por mensagem (a chave AES do socket é estável enquanto
  a conexão durar).
- Verificação de identidade por fingerprint (usar `Signature` e reconhecimento
  de usuário para limitar trust).

Para ambientes hostis, combinar com:
- VLAN/segmentação física.
- `AcceptConnectionsOnlyFromWorkgroups=true`.
- `AllowOnlyHostAddressesFromHostsIni=true`.
- `Signature` configurado.

## 8. Privacidade

- `PostUsageStatistics=true` (default) — envia +1 anônimo a Google Analytics
  com UUID aleatório (`Uuid`). Desligue com `PostUsageStatistics=false`.
- `SearchForNewVersionAtStartup` — contacta `beebeep.net` para checagem de versão.
- Sem telemetria de conteúdo de mensagens.

## 9. Backup e Dados

- `EnableSaveData=false` — BeeBEEP não persiste nada ao sair (modo efêmero).
- `FileTransferBufferSize=65456` bytes por chunk.
- `RemovePartiallyDownloadedFilesAfterDays=5` — limpa arquivos parciais.
- `ClearCacheAfterDays=96` — limpa cache (chats, share) (0 = sempre, -1 = nunca).

## 10. Recomendação de Deploy Seguro

Para máxima segurança em rede compartilhada:

```ini
# beebeep.rc (admin, todas as máquinas)
[BeeBEEP]
DisableEncryptedConnections=false
AllowNotEncryptedConnectionsAlso=false
Signature="MinhaEmpresaBeeBeep2026"
PreventMultipleConnectionsFromSingleHostAddress=true
ConnectionKeyExchangeMethod=1
UserRecognitionMethod=1
AddAccountNameToDataFolder=true
EnableSaveData=true   # opcional, conforme política

[Gui]
ChatAutoSave=false    # conforme política de retenção
```