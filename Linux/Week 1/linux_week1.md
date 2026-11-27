# Linux practicum week 1

Thijs en Roan, groep 10.

## Opdracht 1: Basis commando's

### 1a) Listing

We zoeken met find op naam en datum en filteren met grep -l op inhoud. -xdev blijft op het root-bestandssysteem, anders loopt de zoektocht ook door de host-mount.

```bash
find / -xdev -type f -name "*.java" -mtime -7 -exec grep -l "Main" {} \; 2>/dev/null
```

![1a](images/1a.png)

### 1b) Links

Een harde link is een tweede naam voor dezelfde inode, dus de data blijft na het verwijderen van het doel. Een symbolische link bevat alleen een pad en is dood zodra het doel weg is.

![1b](images/1b.png)

### 1c) Shell

$SHELL toont de login-shell en ps -p $$ de huidige. Bij bash is ~/.bashrc het startup script, bij zsh ~/.zshrc.

```bash
echo $SHELL
ps -p $$ -o pid,comm
```

![1c](images/1c.png)

### 1d) Piping

We geven de processenlijst van ps aux via een pipe aan grep, die de regels met 100 overhoudt.

```bash
ps aux | grep 100
```

![1d](images/1d.png)

### 1e) Path

Met export PATH="$PATH:." zoekt de shell ook in de huidige map. Dezelfde regel in ~/.bashrc maakt dat permanent.

![1e](images/1e.png)

### 1f) Manual page

/string zoekt in de pagina, n gaat naar de volgende match en N terug. Space en b scrollen, q sluit.

![1f](images/1f.png)

### 1g) Default directories

| Directory      | Inhoud                                                              |
| -------------- | ------------------------------------------------------------------- |
| /bin       | Basiscommando's, symlink naar /usr/bin.                         |
| /lib       | Libraries en kernelmodules voor de boot, symlink naar /usr/lib. |
| /media     | Mount-punten voor USB en cd.                                        |
| /boot      | Kernel, initramfs en grub-configuratie.                             |
| /proc      | Virtueel bestandssysteem met proces- en kernelinformatie.           |
| /mnt       | Handmatige mount-punten.                                            |
| /dev       | Device-bestanden.                                                   |
| /root      | Home van root.                                                      |
| /sbin      | Beheercommando's, symlink naar /usr/sbin.                       |
| /etc       | Configuratiebestanden.                                              |
| /usr       | Programma's, libraries en documentatie.                             |
| /usr/share | Gedeelde data zoals man-pagina's.                                   |
| /home      | Home-directories van gebruikers.                                    |
| /var       | Logs, spool en databases.                                           |

![1g](images/1g.png)

### 1h) Bestanden

```bash
which mount ping rm mkfs fdisk rsyslogd
whereis grub lilo
man -w ls
```

| Bestand      | Pad                        | Functie                       |
| ------------ | -------------------------- | ----------------------------- |
| mount    | /usr/bin/mount         | Bestandssystemen aankoppelen. |
| ping     | /usr/bin/ping          | Netwerk testen met ICMP.      |
| rm       | /usr/bin/rm            | Bestanden verwijderen.        |
| mkfs     | /usr/sbin/mkfs         | Bestandssysteem aanmaken.     |
| fdisk    | /usr/sbin/fdisk        | Partities beheren.            |
| rsyslogd | /usr/sbin/rsyslogd     | Systeemlogger.                |
| grub     | /usr/sbin/grub-install | Bootloader.                   |
| lilo     | niet aanwezig              | Oude bootloader.              |

Man-pagina's staan als *.gz in /usr/share/man, netwerkconfiguratie in /etc/network/interfaces en hosts in /etc/hosts.

![1h](images/1h.png)

## Opdracht 2: Systeembeheer

### 2a) Alias voor home

Een alias vervangt de getypte tekst door een commando. bash -ic leest ~/.bashrc, daarom werkt home daarna ook in een nieuwe shell.

```bash
alias home='cd ~'
echo "alias home='cd ~'" >> ~/.bashrc
```

![2a](images/2a.png)

### 2b) Gemounte bestandssystemen

df -h toont de vrije ruimte per bestandssysteem, findmnt de volledige mount-boom.

```bash
df -h
findmnt
mount | head -10
```

![2b-1](images/2b-1.png)

![2b-2](images/2b-2.png)

### 2c) Doel van /proc

/proc is een virtueel bestandssysteem dat de kernel in het geheugen opbouwt. Elk proces heeft een map met zijn PID, daarnaast staan er systeembestanden in.

![2c](images/2c.png)

### 2d) Bestanden in /proc

| Bestand     | Inhoud                      |
| ----------- | --------------------------- |
| version | Kernelversie en build-info. |
| cpuinfo | Info per processor.         |
| meminfo | Geheugengebruik en swap.    |
| ioports | Gebruikte I/O-poorten.      |

![2d](images/2d.png)

### 2e) Device files

| Type         | Naam                       |
| ------------ | -------------------------- |
| IDE          | /dev/hda, /dev/hdb |
| SATA en SCSI | /dev/sda, /dev/sdb |
| NVMe         | /dev/nvme0n1           |
| Virtueel     | /dev/vda               |

Partities krijgen een nummer, zoals /dev/sda1 of /dev/nvme0n1p1.

![2e](images/2e.png)

### 2f) Systeemmeldingen

journalctl -xe toont recente meldingen met uitleg, -p err -b alleen fouten sinds de boot. dmesg toont kernelmeldingen.

```bash
sudo journalctl -xe --no-pager | tail -15
sudo journalctl -p err -b --no-pager | tail -10
sudo dmesg -T | tail -5
```

![2f](images/2f.png)

### 2g) Processen

ps aux geeft een momentopname, top een live overzicht. Beheren gaat met kill, pkill, nice en renice.

```bash
ps aux --sort=-%cpu | head -8
top -b -n 1 | head -12
```

![2g](images/2g.png)

### 2h) Services

start start de service nu, enable zet hem aan bij de boot. Enable maakt een symlink in multi-user.target.wants.

```bash
sudo systemctl start apache2
sudo systemctl enable apache2
systemctl is-enabled apache2
```

![2h](images/2h.png)

## Opdracht 3: Performance monitoring

### 3a) top

Met A wisselen we tussen het normale overzicht en de alternate display. Die toont per resource de grootste verbruikers.

![3a](images/3a.png)

### 3b) vmstat

r is het aantal processen dat op CPU-tijd wacht, b het aantal dat vastzit op I/O. in en cs geven interrupts en context switches per seconde.

```bash
vmstat 1 5
```

![3b](images/3b.png)

### 3c) mpstat

Het systeem heeft 4 CPU's, te zien aan de regels naast all.

```bash
nproc
mpstat -A
```

![3c](images/3c.png)

## Opdracht 4: Users en permissies

### 4a) rwx op directories

r laat de namen in de map zien. w staat aanmaken en verwijderen toe. x geeft toegang tot de map, zonder x opent een bestand niet.

![4a](images/4a.png)

### 4b) rwxrwxrwx

777 is octaal: per groep staat 7 voor rwx (4 + 2 + 1).

```bash
chmod 777 ~/permtest/bestand
```

![4b](images/4b.png)

### 4c) Primaire groep wijzigen

-g zet de primaire groep, -aG voegt een extra groep toe.

```bash
sudo usermod -g testgroep testuser
id testuser
```

![4c](images/4c.png)

### 4d) Gebruikers met SSH-sleutels

We maken per gebruiker een sleutelpaar en zetten de publieke sleutel in authorized_keys. Daarna loggen we in met de private sleutel.

```bash
sudo adduser --disabled-password --gecos "" user1
sudo -u user1 ssh-keygen -t ed25519 -N "" -f /home/user1/.ssh/id_ed25519
sudo -u user1 sh -c 'cat /home/user1/.ssh/id_ed25519.pub >> /home/user1/.ssh/authorized_keys'
sudo chmod 700 /home/user1/.ssh
sudo chmod 600 /home/user1/.ssh/authorized_keys
ssh -i /home/user1/.ssh/id_ed25519 user1@localhost
```

![4d](images/4d.png)

### 4e) Sudoers-groep

-aG voegt sudo toe zonder andere groepen te verwijderen.

```bash
sudo usermod -aG sudo user1
groups user1
```

![4e](images/4e.png)

### 4f) Gedeelde directory

```bash
sudo mkdir -p /home/user1/shared_dir
sudo groupadd shared_usr
sudo usermod -aG shared_usr user1
sudo chgrp shared_usr /home/user1/shared_dir
sudo chmod 2770 /home/user1/shared_dir
```

2770 geeft owner en groep rwx en anderen niets. De 2 is setgid, zodat nieuwe bestanden van shared_usr blijven.

![4f](images/4f.png)

## Opdracht 5: Applicaties installeren

### 5a) Tarballs

-x pakt uit, -z door gzip, -v toont de bestanden en -f geeft het archief.

```bash
tar -xzvf pakket.tar.gz -C /doelmap
```

![5a](images/5a.png)

### 5b) dpkg lijst

dpkg -l toont status, naam, versie, architectuur en beschrijving per package.

```bash
dpkg -l | head -12
```

![5b](images/5b.png)

### 5c) Bestanden van een pakket

dpkg -L toont alle bestanden met volledig pad.

```bash
dpkg -L apache2 | head -20
```

![5c](images/5c.png)

### 5d) apache2 executable

```bash
which apache2
dpkg -L apache2 | grep bin
```

Het uitvoerbare bestand staat op /usr/sbin/apache2.

![5d](images/5d.png)

### 5e) DocumentRoot

```bash
grep -rn "DocumentRoot" /etc/apache2/
```

De variabele staat in /etc/apache2/sites-available/000-default.conf en wijst naar /var/www/html.

![5e](images/5e.png)
