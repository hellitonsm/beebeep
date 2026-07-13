# Changes in 1584

## IPv6 Dual-Stack + Multi-Group Multicast

### NetworkManager — IPv6 availability detection

**New members:**
- `bool isIPv6Available() const` — public method
- `mutable bool m_ipv6Available` — private member, initialized to `false` in constructor

**Detection logic (`isIPv6Available()`):**
- Returns `true` immediately if `m_ipv6Available` is already cached as `true`
- Otherwise iterates `QNetworkInterface::allInterfaces()`, filtering only interfaces with `IsUp` flag
- For each interface, checks `addressEntries()` for any IP with `QAbstractSocket::IPv6Protocol`
- If found, sets `m_ipv6Available = true` and returns `true`
- Cache is reset to `false` in `searchLocalHostAddress()` so interfaces are re-scanned on network change

### Settings — Dual-stack listener and localhost

**`hostAddressToListen()` now returns:**
- `QHostAddress::Any` (dual-stack IPv4+IPv6) if `m_useIPv6` is set, OR if `isIPv6Available()` detects IPv6 support
- `QHostAddress::AnyIPv4` otherwise (original behavior)

**`setLocalUserHost()` now selects:**
- `QHostAddress::LocalHostIPv6` if `m_useIPv6` or `isIPv6Available()`
- `QHostAddress::LocalHost` otherwise (original behavior)

**`defaultMulticastGroupAddresses()` — new method:**
```cpp
QList<QHostAddress> Settings::defaultMulticastGroupAddresses() const
{
  QList<QHostAddress> groups;
  if( !m_useIPv6 || NetworkManager::instance().isIPv6Available() )
    groups.append( QHostAddress( QString( DEFAULT_IPV4_MULTICAST_ADDRESS ) ) );
  if( NetworkManager::instance().isIPv6Available() )
    groups.append( QHostAddress( QString( DEFAULT_IPV6_MULTICAST_ADDRESS ) ) );
  return groups;
}
```
- IPv4 group (`224.0.64.75`) always added unless `m_useIPv6` is set AND IPv6 is unavailable
- IPv6 group (`FF05::6475`) added only if IPv6 is available

### Broadcaster — Multi-group multicast

**Member change:**
- `QHostAddress m_multicastGroupAddress` → `QList<QHostAddress> m_multicastGroupAddresses`

**`multicastGroupAddress()` accessor — now returns by value (not const ref):**
```cpp
inline QHostAddress multicastGroupAddress() const
{
  return m_multicastGroupAddresses.isEmpty() ? QHostAddress() : m_multicastGroupAddresses.first();
}
```

**`startBroadcastServer()` — group list population:**
- Clears `m_multicastGroupAddresses`, then populates from `Settings::instance().defaultMulticastGroupAddresses()` (if `useDefaultMulticastGroupAddress()` is enabled), or appends the single custom address from `Settings::instance().multicastGroupAddress()`
- TTL is now applied unconditionally (the old code skipped TTL for IPv6 — removed the `if( !Settings::instance().useIPv6() )` guard)

**Join/leave/send — iteration over all groups:**
- `joinMulticastGroup()` / `leaveMulticastGroup()` now called in a `foreach` loop over `m_multicastGroupAddresses` for each network interface
- `writeDatagram()` iterates over all groups, sending one datagram per group
- `m_isMulticastDatagramSent` is set based on whether ALL groups were sent successfully
- Loopback detection (`checkLoopbackDatagram()`) uses `m_multicastGroupAddresses.contains()` instead of equality check

### MDnsManager — IPv6 awareness

- Changed from `Settings::instance().useIPv6()` to `NetworkManager::instance().isIPv6Available()`
- This allows mDNS to register IPv6 records automatically when IPv6 is detected at runtime

### Config.h — New constant

- `DEFAULT_IPV6_MULTICAST_ADDRESS` = `FF05::6475` (hex for 64.75)

### Files changed

| File | Changes |
|------|---------|
| `src/core/NetworkManager.h` | +`isIPv6Available()`, +`m_ipv6Available` |
| `src/core/NetworkManager.cpp` | Detection logic, cache reset in `searchLocalHostAddress()` |
| `src/core/Settings.h` | +`defaultMulticastGroupAddresses()` declaration |
| `src/core/Settings.cpp` | Dual-stack listener, IPv6 localhost, new method, include `NetworkManager.h` |
| `src/core/Broadcaster.h` | `QList<QHostAddress>` member, `multicastGroupAddress()` returns by value |
| `src/core/Broadcaster.cpp` | Multi-group join/leave/send, unconditional TTL, loopback check |
| `src/mdns/MDnsManager.cpp` | `isIPv6Available()` instead of `useIPv6()` |
| `.gitignore` | Added `.qmake.stash` |
