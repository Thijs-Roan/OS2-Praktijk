# Linux practicum week 3

Thijs en Roan, groep 10.

## Opdracht 1: RegEx

We zoeken e-mailadressen van Shaw in `Bestand Linux Services - Weekopdracht 3 access_log.txt`.
Volgens de opdracht geldt voor de mailnaam: minimaal 2 en maximaal 99 tekens, het laatste
teken is een letter of een cijfer, en op alle andere posities staan alleen letters en de
tekens `.`, `_` en `-`. Cijfers mogen dus alleen op de laatste positie voorkomen.
Het domein is `shaw.com` of `shaw.net`.

```bash
grep -E -o "[A-Za-z._-]{1,98}[A-Za-z0-9]@shaw\.(com|net)\b" "Bestand Linux Services - Weekopdracht 3 access_log.txt"
```

Uitkomst op de aangeleverde log:

```
ppwctwentynine@shaw.com
```

### Hoe de regex werkt

- `[A-Za-z._-]{1,98}` zijn de tekens vóór het laatste teken. Alleen letters, punt,
  underscore en streepje, dus geen cijfers en geen andere speciale tekens.
- `[A-Za-z0-9]` is het laatste teken en dat mag wel een cijfer zijn.
- Samen is dat minimaal 2 tekens (`{1,98}` plus één) en maximaal 99.
- `@shaw\.(com|net)` is het domein. De punt is ge-escaped, anders matcht hij elk teken.
- `\b` voorkomt dat er iets als `shaw.comx` wordt meegenomen.

### Grensgevallen getest

| Invoer | Match | Waarom |
|---|---|---|
| `a@shaw.com` | nee | mailnaam is 1 teken, minimaal 2 |
| `ab@shaw.com` | ja | geldig |
| `abc1@shaw.com` | ja | cijfer staat op de laatste positie |
| `ab1c@shaw.com` | nee | cijfer staat niet op de laatste positie |
| `ab.cd@shaw.net` | ja | punt is toegestaan |
| `ab$cd@shaw.com` | `cd@shaw.com` | het adres wordt doorbroken door `$`; grep pakt het geldige stuk rechts ervan |

Uitgevoerd met:

```bash
printf 'a@shaw.com\nab@shaw.com\nabc1@shaw.com\nab1c@shaw.com\nab.cd@shaw.net\nab$cd@shaw.com\n' \
  | grep -E -o "[A-Za-z._-]{1,98}[A-Za-z0-9]@shaw\.(com|net)\b"
```

### Twee regels in de log die geen match mogen zijn

In de log staan twee bijna-adressen die bewust buiten de uitkomst vallen:

- `arobin%40shaw.c` is URL-encoded (`%40` is een apenstaartje) en het domein is
  afgekapt tot `shaw.c`. Dat is geen geldig adres volgens de opdracht, dus geen match.
- `ppwctwentynine--at--shaw.com` heeft een uitgeschreven apenstaartje. Ook geen match.

Beide staan in de log, maar horen niet in de lijst met gevonden e-mailadressen.

![screenshot opdracht 1](images/w3-1.png)

## Opdracht 2: Monitoring en logging

### Logging en monitoring, wat is het verschil

Logging legt gebeurtenissen vast: wat is er gebeurd, wanneer, door wie. Het is achteraf
te lezen en te doorzoeken, bijvoorbeeld een Apache-accesslog of de journal van systemd.
Monitoring kijkt naar de toestand van een systeem op dit moment en over tijd: cpu,
geheugen, schijf, netwerk, of een dienst nog leeft. Logging antwoordt op de vraag waarom
er iets misging, monitoring op de vraag of er iets mis is.

In de praktijk heb je beide nodig: monitoring om te zien dat er iets aan de hand is,
logging om uit te zoeken wat het precies was.

### Vergelijking van de opties

| Optie | Voordelen | Nadelen |
|---|---|---|
| Syslog (rsyslog) | Zit standaard op vrijwel elke Linux, heel licht, verzamelt logs van meerdere machines centraal | Alleen logs, geen grafieken. Je moet zelf door tekst zoeken |
| Netdata | Direct na installatie dashboards per seconde, lage belasting, ook logs via de agent | Minder geschikt voor lange historie en voor grote omgevingen |
| Prometheus + Grafana | Krachtig voor tijdreeksen en dashboards, veel integraties, prima voor groei | Meer werk om op te zetten, de configuratie is uitgebreider, Grafana is een aparte laag |
| Andere tools | In overleg met de docent | Afhankelijk van de tool |

Wij gebruiken rsyslog voor het centraal verzamelen van de logs en Netdata voor het
monitoren van beide servers.

### 2a) Monitoring- en logserver

Op de logserver:

```bash
sudo apt update && sudo apt install -y rsyslog netdata
sudo sed -i 's/^#module(load="imudp")/module(load="imudp")/; s/^#input(type="imudp" port="514")/input(type="imudp" port="514")/' /etc/rsyslog.conf
sudo sed -i 's/^#module(load="imtcp")/module(load="imtcp")/; s/^#input(type="imtcp" port="514")/input(type="imtcp" port="514")/' /etc/rsyslog.conf
sudo systemctl restart rsyslog netdata
sudo ss -tulpn | grep 514
```

Netdata is daarna bereikbaar op `http://<ip-logserver>:19999`.

![screenshot 2a](images/w3-2a.png)

### 2b) Tweede server die logs verstuurt

Op de tweede server een eigen logbestand aanmaken en doorsturen naar de logserver:

```bash
echo 'if $programname == "webserver" then @@<ip-logserver>:514
& stop' | sudo tee /etc/rsyslog.d/60-doorsturen.conf
sudo systemctl restart rsyslog
logger -t webserver "test vanaf de tweede server"
```

Op de logserver controleren:

```bash
sudo tail -f /var/log/syslog | grep webserver
```

![screenshot 2b](images/w3-2b.png)

### 2c) Webserver met logverzameling

```bash
sudo apt install -y apache2
sudo sed -i 's|^ErrorLog .*|ErrorLog syslog:local1|' /etc/apache2/apache2.conf
echo 'local1.* @@<ip-logserver>:514' | sudo tee /etc/rsyslog.d/61-apache.conf
sudo systemctl restart apache2 rsyslog
curl -s -o /dev/null http://localhost/
```

De regels komen nu binnen op de logserver en zijn daar te filteren met `grep apache`.
Daarnaast toont Netdata op de logserver het cpu- en netwerkgebruik van de tweede server.

![screenshot 2c](images/w3-3.png)

### 2d) Hardening van de webserver

Het script `hardening_webserver.sh` past vijf technieken toe:

1. Directory listing uit, zodat de inhoud van mappen niet zichtbaar is.
2. Server-signature verbergen, zodat de versie van Apache niet te zien is.
3. Alleen de methodes GET, POST en HEAD toestaan.
4. Beveiligingsheaders meesturen: `X-Content-Type-Options`, `X-Frame-Options`,
   `Referrer-Policy` en `Strict-Transport-Security` bij HTTPS.
5. Bestandsrechten op de webroot strak zetten en automatische updates aanzetten.

```bash
sudo ./hardening_webserver.sh
```

Controleren:

```bash
curl -sI http://localhost/ | grep -iE "server|x-content|x-frame|referrer"
```

![screenshot 2d](images/w3-4.png)

### Wat je hiermee hebt aangetoond

De webserver stuurt zijn logs naar één centrale plek, de monitoring laat zien of beide
servers gezond zijn, en de hardening maakt de standaardinstallatie een stuk minder
aantrekkelijk om aan te vallen.
