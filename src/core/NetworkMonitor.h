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

#ifndef BEEBEEP_NETWORKMONITOR_H
#define BEEBEEP_NETWORKMONITOR_H

#include "Config.h"


class NetworkMonitor : public QObject
{
  Q_OBJECT
public:
  explicit NetworkMonitor( QObject* parent = Q_NULLPTR );
  virtual ~NetworkMonitor();

  bool isOnline() const;
  void checkNetworkStatus();

signals:
  void networkConfigurationChanged();
  void onlineStateChanged( bool is_online );
  void interfaceStateChanged( bool is_connected, const QHostAddress& address, const QString& interface_name );

private:
  void checkInterfaces();

  QSet<QString> m_activeInterfaces;
  bool m_wasOnline;

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
  QNetworkConfigurationManager* mp_netConfManager;
#endif
};


inline bool NetworkMonitor::isOnline() const { return !m_activeInterfaces.isEmpty(); }

#endif // BEEBEEP_NETWORKMONITOR_H
