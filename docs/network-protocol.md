# BeeBEEP — Protocolo de Rede e Descoberta

## 1. Portas e Endereços

| Função | Protocolo | Porta padrão | Config |
|--------|-----------|----------------|--------|
| Descoberta de usuários | UDP | 36475 | `BroadcastPort` |
| Chat e controle | TCP | 6475 | `DefaultListenerPort` |
| Transferência de arquivos | TCP | 6476 | `DefaultFileTransferPort` |
| Multicast group | UDP | 239.255.64.75 | `MulticastGroupAddress` |
| mDNS (ZeroConf) | UDP | 5353 | DNS record `_beebeep._tcp` |

As portas podem ser alteradas via `beebeep.rc` (admin) ou `beebeep.ini` (usuário).
No Windows o `FirewallManager` abre as portas automaticamente.

## 2. Mecanismos de Descoberta de Usuários

BeeBEEP usa até 3 mecanismos paralelos para localizar peers na LAN:

### 2.1 Broadcast UDP (padrão)

`Broadcaster` envia um datagrama pequeno `HI` na porta 36475 para o(s)
endereço(s) de broadcast da(s) subnet(s) detectada(s).

Opções relevantes (`beebeep.rc`):
- `BroadcastOnlyToHostsIni=true` — usa apenas IPs do `beehosts.ini`.
- `BroadcastToLocalSubnet=true` — sempre inclui subnet local.
- `BroadcastToOfflineUsers=true` — inclui usuários conhecidos offline.
- `TickIntervalBroadcasting` — intervalo entre broadcasts (0=desativado).

Resposta: cada peer respondendo envia seu `UserRecord` (nickname, host, VCard
resumida) sobre TCP após conectar no `DefaultListenerPort`.

### 2.2 Multicast UDP (opcional)

Junta-se ao grupo `MulticastGroupAddress` (default 239.255.64.75).
TTL configurável via `IpMulticastTtl` (1..255, padrão 1).

- `UseOnlyMulticast=true` — desativa broadcast, usa só multicast.
- `DisableMulticast=true` — desativa multicast.

### 2.3 mDNS / ZeroConf (macOS default)

Registra serviço `_beebeep._tcp` via `src/mdns/`. Ativado por:
- `UseMulticastDns=true` (padrão true no macOS, false nos demais).

### 2.4 Hive

Quando `UseHive=true` (default), após conectar, peers trocam listas de
usuários que conhecem. Permite descobrir usuários fora da subnet local
(em outra VLAN, por exemplo, roteada via um peer intermediário).

Veja `src/core/Hive.cpp`.

## 3. Estabelecimento de Conexão TCP

```
A (descobridor)            B (peer existente)
  ─── HI (UDP broadcast) ────────►
                              │ recebe datagrama
                              ▼
  ◄─── accept TCP (6475) ──── Listener::onNewConnection
   ConnectionSocket A <-> ConnectionSocket B
        handshake ECDH (ver security.md)
        login: UserRecord, VCard
        ready p/ Chat, FileTransfer, ShareDesktop
```

Fluxo oposto também é possível: qualquer lado pode iniciar TCP.

### 3.1 Opções de Conexão

- `PreventMultipleConnectionsFromSingleHostAddress=true` (default) — bloqueia
  múltiplas conexões do mesmo IP.
- `CheckUserConnectedFromDatagramIp=true` — evita duplicatas usando IP do datagrama.
- `SkipLocalHardwareAddresses` — lista de MACs a ignorar.
- `AllowOnlyHostAddressesFromHostsIni=true` — ACL via `beehosts.ini`.
- `AcceptConnectionsOnlyFromWorkgroups=true` — apenas membros de workgroups.
- `UseLowDelayOptionOnSocket=true` — TCP_NODELAY.
- `UseKeepAliveOptionInSocket=true` — keepalive TCP.
- `DelayConnectionAtStartup=3000` — espera plugar rede primeiro.
- `DelayContactUsers_ms=9000` — delay antes de contatar usuários recém-descobertos.

## 4. Formato dos Datagrams e Pacotes

### 4.1 Datagram UDP "HI"

Datagrama pequena contendo marcação do protocolo e versão. Parse em
`Broadcaster.cpp` / `Protocol.cpp`.

### 4.2 Pacote TCP

Cada pacote serializado por `Protocol.cpp` segue formato do `DataStream`
(versão em `Version.h`). Estrutura lógica:

```
[ marca 4 bytes ]
[ versão do protocolo (2 bytes) ]
[ código da mensagem (1 byte) ]
[ payload serializado via QDataStream ]
[ checksum opcional ]
```

A seriação é `QDataStream` do Qt. Antes da gravação no socket, o payload
pode ser comprimido com zlib (`DisableConnectionSocketDataCompression=false`).

Categorias de mensagem (códigos em `Protocol.h`):
- `HI`, `HELLO`, `BYE`
- `USER_RECORD`, `VCard`, `USER_STATUS`
- `CHAT_MESSAGE`, `CHAT_RECEIVED`, `CHAT_TYPING`
- `FILE_TRANSFER_REQUEST`, `FILE_TRANSFER_DATA`, `FILE_TRANSFER_ACK`
- `SHARE_DESKTOP_DATA`, `SHARE_DESKTOP_REQUEST`
- `VOICE_MESSAGE`, `VOICE_CHAT_*`
- `HIVE_*`

## 5. Status de Usuário

Mapeamento em `User.h`:

| Valor | Status |
|-------|--------|
| 0 | Offline |
| 1 | Online |
| 2 | Busy |
| 3 | Away (auto quando ocioso via `UserAwayTimeout`) |

O `TickManager` periodicamente (`TickIntervalCheckIdle`, default 10 s)
verifica ociosidade e altera status.

## 6. Reconhecimento de Usuário

`UserRecognitionMethod` (em `beebeep.rc`):

| Valor | Método |
|-------|--------|
| 0 | RecognizeByDefaultMethod (default) |
| 1 | RecognizeByAccountAndDomain |
| 2 | RecognizeByAccount |
| 3 | RecognizeByNickname |

Útil em Active Directory ou ambientes com contas compartilhadas.

## 7. Workgroups

Workgroups são subconjuntos lógicos de usuários (ex.: "TI", "RH"). Criadas
localmente e sincronizadas via `Hive`. Controlam aceitação de conexões
(`AcceptConnectionsOnlyFromWorkgroups=true`).

Persistido em `beebeep.ini`: `UserPathList`, `Workgroups`.

## 8. Timeouts Importantes

| Constante | Default | Descrição |
|-----------|---------|-----------|
| `ConnectionTimeout` | 5000 ms | Tempo máximo p/ handshake TCP |
| `ConnectionActivityTimeout_ms` | 30000 ms | Sem atividade → fecha conexão |
| `MessageNotReceivedTimeout_ms` | 7000 ms | ACK de recebimento de mensagem |
| `WritingTimeout` | 3000 ms | Timeout escrita no socket |
| `FileTransferConfirmTimeout` | 30000 ms | Confirmação do destinatário |
| `SystemTrayMessageTimeout` | 2000 ms | Notificação no tray |
| `TickIntervalCheckIdle` | 10 s | Verificação de ociosidade |
| `TickIntervalCheckNetwork` | 7 s | Verificação de mudanças de rede |

## 9. IPv6

`UseIpv6=true` habilita protocolo IPv6. BeeBEEP é otimizado para IPv4;
recomenda-se apenas se a rede suporta *somente* IPv6.

## 10. Subnets Preferenciais

`PreferredSubnets="10.184.9.255,10.184.15.255"` — BeeBEEP procurará a
subnet local nesta lista, útil em ambientes com várias interfaces.

## 11. Proxy

`DisableSystemProxyForConnections=true` (default false) — bypassa proxy
do SO para conexões LAN locais (evita lentidão desnecessária).

## 12. Exemplo de Topologia

```
              [Subnet 10.0.0.0/24]
                 ┌───────┴───────┐
            User A             User B   (broadcast UDP se descobrem)
              │                   │
              └── TCP 6475 ───────┘  (chat criptografado)
              └── TCP 6476 ───────┘  (file transfer)
                       │
                    User C  (alcançado via HIVE: B conhece C)
```