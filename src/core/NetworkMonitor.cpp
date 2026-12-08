//////////////////////////////////////////////////////////////////////
//
// BeeBEEP Copyright (C) 2010-2023 Marco Mastroddi
//
// BeeBEEP is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published
// by the Free Software Foundation, either version 3 of the License,
// or (at your option) any later version.
//
// BeeBEEP is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with BeeBEEP. If not, see <http://www.gnu.org/licenses/>.
//
// Author: Marco Mastroddi <marco.mastroddi(AT)gmail.com>
//
//////////////////////////////////////////////////////////////////////

#include "NetworkMonitor.h"

NetworkMonitor::NetworkMonitor( QObject* parent )
  : QObject( parent ), m_wasOnline( false )
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
  , mp_netConfManager( Q_NULLPTR )
#endif
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 1, 0)
  if( QNetworkInformation::loadDefaultBackend() )
  {
    QNetworkInformation* net_info = QNetworkInformation::instance();
    if( net_info )
    {
      connect( net_info, &QNetworkInformation::reachabilityChanged,
               this, &NetworkMonitor::checkNetworkStatus );
      connect( net_info, &QNetworkInformation::isOnlineChanged,
               this, &NetworkMonitor::checkNetworkStatus );
    }
  }
  else
    qWarning() << "Failed to load QNetworkInformation default backend.";
#elif QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
  mp_netConfManager = new QNetworkConfigurationManager;
  connect( mp_netConfManager, &QNetworkConfigurationManager::configurationChanged,
           this, &NetworkMonitor::checkNetworkStatus );
  connect( mp_netConfManager, &QNetworkConfigurationManager::configurationAdded,
           this, &NetworkMonitor::checkNetworkStatus );
  connect( mp_netConfManager, &QNetworkConfigurationManager::configurationRemoved,
           this, &NetworkMonitor::checkNetworkStatus );
  connect( mp_netConfManager, &QNetworkConfigurationManager::onlineStateChanged,
           this, &NetworkMonitor::checkNetworkStatus );
#endif
}

NetworkMonitor::~NetworkMonitor()
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
  delete mp_netConfManager;
#endif
}

void NetworkMonitor::checkNetworkStatus()
{
  checkInterfaces();
}

void NetworkMonitor::checkInterfaces()
{
  QSet<QString> current_interfaces;
  const QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();

  for( const QNetworkInterface& net_interface : interfaces )
  {
    const QString iface_name = net_interface.name();
    QNetworkInterface::InterfaceFlags flags = net_interface.flags();

    if( flags.testFlag( QNetworkInterface::IsLoopBack ) )
      continue;
    if( !flags.testFlag( QNetworkInterface::IsUp ) || !flags.testFlag( QNetworkInterface::IsRunning ) )
      continue;

    // Do not reject Virtual/TAP/TUN adapters or VPNs: a bridged adapter can
    // provide BeeBEEP connectivity. NetworkManager applies any local policy.
    QHostAddress valid_address;
    const QList<QNetworkAddressEntry> entries = net_interface.addressEntries();
    for( const QNetworkAddressEntry& entry : entries )
    {
      QHostAddress addr = entry.ip();
      if( addr.isLoopback() || addr.isLinkLocal() || addr.isNull() )
        continue;

      if( addr.protocol() == QAbstractSocket::IPv4Protocol || addr.protocol() == QAbstractSocket::IPv6Protocol )
      {
        valid_address = addr;
        break;
      }
    }

    if( valid_address.isNull() )
      continue;

    current_interfaces.insert( iface_name );
    if( !m_activeInterfaces.contains( iface_name ) )
    {
      emit interfaceStateChanged( true, valid_address, iface_name );
      emit networkConfigurationChanged();
    }
  }

  foreach( const QString& old_iface, m_activeInterfaces )
  {
    if( !current_interfaces.contains( old_iface ) )
    {
      emit interfaceStateChanged( false, QHostAddress(), old_iface );
      emit networkConfigurationChanged();
    }
  }

  m_activeInterfaces = current_interfaces;

  const bool currently_online = isOnline();
  if( currently_online != m_wasOnline )
  {
    m_wasOnline = currently_online;
    emit onlineStateChanged( currently_online );
  }
}
