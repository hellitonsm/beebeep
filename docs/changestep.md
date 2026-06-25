# Versionamento do BeeBEEP

## Estrutura

A versão do BeeBEEP é composta por três números:

```
5.9.1 (build 1584, proto 95)
│ │ │         │        │
│ │ │         │        └── Protocolo de rede (BEEBEEP_PROTO_VERSION)
│ │ │         └─────────── Build number (BEEBEEP_BUILD)
│ │ └───────────────────── Patch release
│ └─────────────────────── Minor release
└───────────────────────── Major release
```

## Arquivo de definição

`src/core/Version.h`:

| Constante | Valor | Descrição |
|-----------|-------|-----------|
| `BEEBEEP_VERSION` | `"5.9.1"` | Versão semântica (major.minor.patch) |
| `BEEBEEP_BUILD` | `1584` | Número de build sequencial (incrementa a cada mudança relevante) |
| `BEEBEEP_PROTO_VERSION` | `95` | Versão do protocolo de rede (incrementa quando há mudança incompatível no protocolo) |
| `BEEBEEP_SETTINGS_VERSION` | `18` | Versão do formato de configuração salva |

## Onde a versão aparece

| Local | Formato | Exemplo |
|-------|---------|---------|
| `src/core/Version.h` | `BEEBEEP_BUILD = N` | `1584` |
| Janela "About" do programa | Nome + versão | `BeeBEEP 5.9.1` |
| `beebeep.ini` (`[Version]` → `Program`) | String completa | `BeeBEEP 5.9.1 (b1584, p95)` |
| `CHANGELOG.txt` | `BeeBEEP X.Y.Z-build` | `BeeBEEP 5.9.1-1584 (dev)` |
| `docs/overview.md` | Versão atual | `5.9.1 (build 1584)` |
| `docs/configuration.md` | String INI | `BeeBEEP 5.9.1 (b1584, p95)` |

## Histórico de builds recentes

| Build | Versão | Mudanças |
|-------|--------|----------|
| 1584 | 5.9.1 | IPv6 dual-stack + multi-grupo multicast |
| 1583 | 5.9.1 | (build anterior) |
