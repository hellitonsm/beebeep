# BeeBEEP — Sistema de Plugins

## 1. Visão Geral

BeeBEEP suporta **plugins carregados dinamicamente** via `QtPlugin`.
Eles permitem estender o comportamento do chat (ex.: transformar texto
mostrado) ou adicionar miniaplicativos (jogos como Tetris e Life).

Os plugins são `.so` (Linux), `.dll` (Windows) ou `.dylib` (macOS),
carregados pelo `PluginManager` em `PluginManager.cpp` (`src/core/`).

O caminho é configurável via opção `PluginPath` (em `beebeep.ini` → `[Gui]`)

## 2. Interface Base — `PluginInterface`

Declarada em `src/Interfaces.h`:

```cpp
class PluginInterface
{
public:
  virtual ~PluginInterface() {}
  virtual void setEnabled( bool );
  virtual bool isEnabled() const;

  virtual QString name() const = 0;        // ex.: "Tetris Game"
  virtual QString version() const = 0;     // ex.: "1.0.0"
  virtual QString help() const = 0;
  virtual QString author() const = 0;
  virtual QString iconFileName() const = 0;
  virtual QIcon icon() const = 0;

  // 100 High, 1000 Normal, 10000 Low
  virtual int priority() const = 0;
  virtual QString coreVersion() const = 0; // BeeBEEP compatível
protected:
  bool m_isEnabled;
};
```

## 3. Interface Especializada — `TextMarkerInterface`

Para plugins que transformam o texto do chat (markdown-like, formatação,
riscado, numeração, etc.):

```cpp
class TextMarkerInterface : public PluginInterface
{
public:
  virtual bool parseBeforeSending() const = 0;
  virtual QString openCommand() const = 0;   // ex.: "[rainbow]"
  virtual QString closeCommand() const = 0;  // ex.: "[/rainbow]"
  virtual QString openString() const = 0;
  virtual QString closeString() const = 0;
  virtual void initParser( const QString& ) = 0;     // entre open e close
  virtual QString parseString( const QString& ) = 0;
};

Q_DECLARE_INTERFACE( TextMarkerInterface,
                     "beebeep.plugin.TextMarkerInterface/2.0" )
```

Versionamento da interface: **2.0**.

## 4. Plugins de Exemplo

O diretório `plugins/` contém exemplos canônicos:

| Plugin | Tipo | Descrição |
|--------|------|-----------|
| `lifegame` | Plugin UI | Mini-visualizador do Conway's Game of Life |
| `tetrisgame` | Plugin UI | Mini-jogo Tetris |
| `numbertextmarker` | TextMarker | Numerar linhas de código |
| `rainbowtextmarker` | TextMarker | Colorir texto em arco-íris |
| `regularboldtextmarker` | TextMarker | Aplicar `**negrito**` style |

Cada plugin tem seu `.pro` próprio e é compilado separadamente para `.so/.dll`.
O `plugins.pri` / `plugins.pro` orquestra o build dos plugins de exemplo.

## 5. Gerenciador (PluginManager)

`src/core/PluginManager.cpp`:

1. Procura em `PluginPath` (default = pasta do executável ou `lib/beebeep/`).
2. Para cada arquivo `.so/.dll/.dylib`, tenta `QPluginLoader::load()`.
3. Verifica `coreVersion()` compatível com `BEEBEEP_VERSION` instável.
4. Instancia e adiciona a `m_plugins`. Ordena por `priority()`.
5. Emite `pluginLoaded( pluginName )` para a GUI atualizar a lista.

## 6. GUI de Plugins

`GuiPluginManager.ui` mostra a lista de plugins com:
- Status (enabled/disabled).
- Botões habilitar/desabilitar.
- Versão e autor.
- Ajuda `help()` renderizada.

Acesso via menu Tools → Plugins.

## 7. Como criar um TextMarker Plugin

```cpp
// MyPlugin.h
class MyPlugin : public QObject, public TextMarkerInterface
{
  Q_OBJECT
  Q_PLUGIN_METADATA( IID "beebeep.plugin.TextMarkerInterface/2.0" )
  Q_INTERFACES( TextMarkerInterface )
public:
  QString name() const override { return "My Marker"; }
  QString version() const override { return "1.0"; }
  QString help() const override { return "Aplica NEON"; }
  QString author() const override { return "Você"; }
  QString iconFileName() const override { return "my.png"; }
  QIcon    icon() const override {}
  int      priority() const override { return 1000; }
  QString  coreVersion() const override { return "5.9.1"; }

  bool parseBeforeSending() const override { return false; }
  QString openCommand() const override  { return "[neon]"; }
  QString closeCommand() const override { return "[/neon]"; }
  QString openString() const override  { return "<span style='...'>"; }
  QString closeString() const override { return "</span>"; }
  void    initParser( const QString& ) override {}
  QString parseString( const QString& s ) override { return s; }
};
```

## 8. Compatibilidade

- A versão interface `TextMarkerInterface` é `2.0`. Plugins antigos (1.0)
  não carregam mais.
- `coreVersion()` deve bater com a versão BeeBEEP ou o plugin é recusado
  com aviso no log.

## 9. Segurança

- Plugins são **executáveis carregados no processo** do BeeBEEP. Um plugin
  malicioso não é sandboxed. Verifique a proveniência do `.so/.dll`.
- `DisableMenuSettings` no `beebeep.rc` esconde o acesso (útil em lab).
- Plugins não têm acesso direto ao `Core`; eles operam sobre texto.
  Plugins com UI podem mostrar modais próprios.