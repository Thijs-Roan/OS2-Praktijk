#include <stdio.h>

/* week3-1.c - opdracht 1, files.
 * Leest een tekstbestand, telt de zichtbare tekens en schrijft een kopie
 * waarin elk teken een ASCII-waarde opschuift.
 * Gebruik: ./week3-1 [bronbestand] [doelbestand]
 */

#define STANDAARD_BRON "input.txt"
#define STANDAARD_DOEL "output.txt"

static int isZichtbaar( int teken );
static int schuifOp( int teken );

int main( int argc, char *argv[] )
{
    const char *bronNaam = ( argc > 1 ) ? argv[1] : STANDAARD_BRON;
    const char *doelNaam = ( argc > 2 ) ? argv[2] : STANDAARD_DOEL;

    FILE *bron;
    FILE *doel;
    int teken;
    int zichtbareTekens = 0;

    bron = fopen( bronNaam, "r" );
    if ( bron == NULL )
    {
        fprintf( stderr, "Kan '%s' niet openen.\n", bronNaam );
        return 1;
    }

    doel = fopen( doelNaam, "w" );
    if ( doel == NULL )
    {
        fprintf( stderr, "Kan '%s' niet schrijven.\n", doelNaam );
        fclose( bron );
        return 1;
    }

    while ( ( teken = fgetc( bron ) ) != EOF )
    {
        if ( isZichtbaar( teken ) )
        {
            zichtbareTekens++;
        }

        fputc( schuifOp( teken ), doel );
    }

    fclose( bron );
    fclose( doel );

    printf( "Bestand: %s\n", bronNaam );
    printf( "Zichtbare tekens: %d\n", zichtbareTekens );
    printf( "Kopie geschreven naar: %s\n", doelNaam );

    return 0;
}

/* Zichtbaar: geen stuurteken en geen regelovergang. */
static int isZichtbaar( int teken )
{
    if ( teken == EOF )
    {
        return 0;
    }
    if ( teken < 32 || teken == 127 )
    {
        return 0;
    }
    return 1;
}

/* Schuift een teken een op, behalve als het resultaat een stuurteken wordt. */
static int schuifOp( int teken )
{
    int verschoven;

    if ( teken == EOF )
    {
        return teken;
    }

    verschoven = teken + 1;

    if ( verschoven < 32 || verschoven == 127 )
    {
        return teken;
    }

    return verschoven;
}
