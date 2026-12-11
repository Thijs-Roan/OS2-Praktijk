#!/usr/bin/env bash
# hardening_webserver.sh - basishardening voor een Apache-webserver.
# Gebruik: sudo ./hardening_webserver.sh
# Test op Debian/Ubuntu met Apache 2.4.
set -euo pipefail

if [[ $EUID -ne 0 ]]; then
  echo "Draai dit script met sudo." >&2
  exit 1
fi

CONF_DIR=/etc/apache2/conf-available
# De naam begint met zz- zodat dit bestand als laatste geladen wordt en de
# standaardwaarden uit security.conf overschrijft.
CONF=$CONF_DIR/zz-hardening.conf
WEBROOT=/var/www/html

if ! command -v apache2 >/dev/null 2>&1; then
  echo "Apache is niet geinstalleerd. Installeer eerst: apt install apache2" >&2
  exit 1
fi

echo "1/5 Directory listing uitzetten en server-versie verbergen"
cat >"$CONF" <<'EOF'
# Directory listing uit
<Directory /var/www/>
    Options -Indexes +FollowSymLinks
    AllowOverride None
    Require all granted
</Directory>

# Versie-informatie van Apache en PHP niet prijsgeven
ServerSignature Off
ServerTokens Prod
EOF

echo "2/5 Alleen GET, POST en HEAD toestaan"
cat >>"$CONF" <<'EOF'

# Ongebruikelijke methodes weigeren
<Location />
    <LimitExcept GET POST HEAD>
        Require all denied
    </LimitExcept>
</Location>
EOF

echo "3/5 Beveiligingsheaders meesturen"
if ! a2enmod headers >/dev/null 2>&1; then
  echo "   headers-module kon niet aangezet worden" >&2
fi
cat >>"$CONF" <<'EOF'

<IfModule mod_headers.c>
    Header always set X-Content-Type-Options "nosniff"
    Header always set X-Frame-Options "SAMEORIGIN"
    Header always set Referrer-Policy "strict-origin-when-cross-origin"
    Header always set Strict-Transport-Security "max-age=31536000; includeSubDomains"
    Header always unset X-Powered-By
</IfModule>
EOF

echo "4/5 Bestandsrechten op de webroot strak zetten"
if [[ -d $WEBROOT ]]; then
  chown -R root:root "$WEBROOT"
  find "$WEBROOT" -type d -exec chmod 755 {} +
  find "$WEBROOT" -type f -exec chmod 644 {} +
else
  echo "   $WEBROOT bestaat niet, overgeslagen" >&2
fi

echo "5/5 Automatische updates aanzetten"
if command -v unattended-upgrade >/dev/null 2>&1; then
  cat >/etc/apt/apt.conf.d/20auto-upgrades <<'EOF'
APT::Periodic::Update-Package-Lists "1";
APT::Periodic::Unattended-Upgrade "1";
EOF
else
  echo "   unattended-upgrades niet gevonden, installeren met: apt install unattended-upgrades" >&2
fi

a2enconf zz-hardening >/dev/null
apache2ctl configtest

if command -v systemctl >/dev/null 2>&1 && [[ -d /run/systemd/system ]]; then
  systemctl reload apache2
else
  # Geen systemd (bijvoorbeeld in een container): Apache zelf herladen
  apache2ctl graceful
fi

echo
echo "Klaar. Controleer met:"
echo "  curl -sI http://localhost/ | grep -iE 'server|x-content|x-frame|referrer'"
