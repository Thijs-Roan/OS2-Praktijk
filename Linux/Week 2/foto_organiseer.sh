#!/bin/bash
#
# foto_organiseer.sh
#
# Sorteert foto's uit een map in submappen op basis van de maand of het
# weeknummer waarin ze zijn gemaakt. Na het kopieren wordt met md5 gecontroleerd
# of de kopie identiek is aan het origineel; pas dan wordt het origineel
# verwijderd.
#
# Gebruik:
#   ./foto_organiseer.sh <map-met-fotos> maand
#   ./foto_organiseer.sh <map-met-fotos> week
#
# Gemaakt door Thijs en Roan (groep 10), OS2 Praktijk week 2.

set -u

# Bestandstypen die als foto worden gezien (kleine letters, spatie-gescheiden).
PHOTO_EXTENSIONS="jpg jpeg png gif bmp tif tiff heic webp"

# ---------------------------------------------------------------------------
# Hulpjes
# ---------------------------------------------------------------------------

# Toon hoe het script gebruikt moet worden.
usage() {
    cat <<EOF
Gebruik: $(basename "$0") <map> <maand|week>

  <map>          map met de foto's die je wilt organiseren
  <maand|week>   maand  -> submappen zoals 2024-01, 2024-02, ...
                 week   -> submappen zoals week-01, week-02, ...

Voorbeeld:
  $(basename "$0") ~/Afbeeldingen/fotos maand
EOF
}

# Gewone melding (voortgang).
log() {
    printf '[INFO] %s\n' "$*"
}

# Foutmelding naar stderr.
warn() {
    printf '[FOUT] %s\n' "$*" >&2
}

# MD5-hash van een bestand. GNU md5sum op Linux, md5 op macOS/BSD.
file_hash() {
    if command -v md5sum >/dev/null 2>&1; then
        md5sum "$1" | cut -d' ' -f1
    else
        md5 -q "$1"
    fi
}

# Wijzigingsdatum (laatst aangepast) van een bestand als unix-tijd.
file_mtime() {
    if stat -c %Y "$1" >/dev/null 2>&1; then
        stat -c %Y "$1"        # GNU coreutils
    else
        stat -f %m "$1"        # BSD / macOS
    fi
}

# Zet een unix-tijd om naar een datum-string volgens strftime-formaat.
format_epoch() {
    local epoch=$1 format=$2
    if date -d "@$epoch" +"$format" >/dev/null 2>&1; then
        date -d "@$epoch" +"$format"        # GNU date
    else
        date -r "$epoch" +"$format"         # BSD / macOS
    fi
}

# Controleer of een bestandsnaam een foto-extension heeft.
is_photo() {
    local name=$1 extension
    extension=${name##*.}
    extension=$(printf '%s' "$extension" | tr '[:upper:]' '[:lower:]')
    case " $PHOTO_EXTENSIONS " in
        *" $extension "*) return 0 ;;
        *) return 1 ;;
    esac
}

# ---------------------------------------------------------------------------
# 1. Parametercontrole
# ---------------------------------------------------------------------------

if [ "$#" -ne 2 ]; then
    warn "Je moet precies twee parameters opgeven."
    usage
    exit 1
fi

source_dir=$1
sort_mode=$2

if [ ! -d "$source_dir" ]; then
    warn "'$source_dir' is geen bestaande map."
    exit 1
fi

case "$sort_mode" in
    maand|week) ;;
    *)
        warn "Tweede parameter moet 'maand' of 'week' zijn, niet '$sort_mode'."
        usage
        exit 1
        ;;
esac

# ---------------------------------------------------------------------------
# 2. Alle foto's langsgaan en in de juiste submap zetten
# ---------------------------------------------------------------------------

shopt -s nullglob nocaseglob

total=0
moved=0
duplicates=0
failed=0

for photo in "$source_dir"/*; do
    # Submappen en andere niet-foto-bestanden overslaan.
    [ -f "$photo" ] || continue
    is_photo "$photo" || continue

    total=$((total + 1))

    # Submap bepalen op basis van de datum van het bestand.
    epoch=$(file_mtime "$photo")
    if [ "$sort_mode" = "maand" ]; then
        sub_dir=$(format_epoch "$epoch" "%Y-%m")     # bijvoorbeeld 2024-01
    else
        sub_dir="week-$(format_epoch "$epoch" "%V")" # bijvoorbeeld week-01
    fi

    target_dir="$source_dir/$sub_dir"
    if ! mkdir -p "$target_dir"; then
        warn "Kon submap '$target_dir' niet aanmaken, '$photo' overgeslagen."
        failed=$((failed + 1))
        continue
    fi

    file_name=$(basename "$photo")
    target="$target_dir/$file_name"

    # Bestaat er al een bestand met dezelfde naam in de doelmap?
    if [ -e "$target" ]; then
        if [ "$(file_hash "$photo")" = "$(file_hash "$target")" ]; then
            # Zelfde foto staat er al: origineel mag weg.
            rm -f -- "$photo"
            log "Dubbel: '$file_name' bestaat al in '$sub_dir', origineel verwijderd."
            duplicates=$((duplicates + 1))
            continue
        fi

        # Andere foto met dezelfde naam: unieke naam verzinnen.
        base_name=${file_name%.*}
        extension=${file_name##*.}
        counter=1
        while [ -e "$target" ]; do
            target="$target_dir/${base_name}_$counter.$extension"
            counter=$((counter + 1))
        done
        log "'$file_name' bestaat al in '$sub_dir'; opgeslagen als '$(basename "$target")'."
    fi

    # 3. Kopieren. Bij een fout blijft het origineel staan.
    if ! cp -p -- "$photo" "$target"; then
        warn "Kopieren van '$file_name' naar '$sub_dir' mislukt; origineel blijft staan."
        rm -f -- "$target"
        failed=$((failed + 1))
        continue
    fi

    # 4. Hashcontrole: alleen verwijderen als de kopie identiek is.
    original_hash=$(file_hash "$photo")
    copy_hash=$(file_hash "$target")

    if [ -n "$original_hash" ] && [ "$original_hash" = "$copy_hash" ]; then
        rm -f -- "$photo"
        log "Verplaatst: '$file_name' -> '$sub_dir/'."
        moved=$((moved + 1))
    else
        warn "Hash van '$file_name' komt niet overeen na kopieren; kopie verwijderd, origineel blijft staan."
        rm -f -- "$target"
        failed=$((failed + 1))
    fi
done

# ---------------------------------------------------------------------------
# 5. Samenvatting
# ---------------------------------------------------------------------------

log "Klaar: $total foto('s) gevonden, $moved verplaatst, $duplicates dubbel, $failed mislukt."

if [ "$failed" -gt 0 ]; then
    exit 1
fi

exit 0
