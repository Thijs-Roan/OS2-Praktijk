#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* week3-2.c - opdracht 2, memory allocation.
 * Slaat personen op in een lijst die met malloc() begint en met realloc()
 * groeit. Na elke invoer wordt de hele lijst geprint.
 * Gebruik: ./week3-2
 */

#define NAAM_LENGTE 64
#define LEEFTIJD_LENGTE 16

typedef struct
{
    char *naam;
    int leeftijd;
} Persoon;

static void verwijderEnter( char *tekst );
static void printPersonen( const Persoon *personen, int aantal );
static void geefPersonenVrij( Persoon *personen, int aantal );

int main( void )
{
    Persoon *personen = NULL;
    int aantal = 0;
    char naamInvoer[NAAM_LENGTE];
    char leeftijdInvoer[LEEFTIJD_LENGTE];

    for ( ;; )
    {
        printf( "Naam (leeg om te stoppen): " );
        if ( fgets( naamInvoer, NAAM_LENGTE, stdin ) == NULL )
        {
            break;
        }
        verwijderEnter( naamInvoer );

        if ( naamInvoer[0] == '\0' )
        {
            break;
        }

        printf( "Leeftijd: " );
        if ( fgets( leeftijdInvoer, LEEFTIJD_LENGTE, stdin ) == NULL )
        {
            break;
        }

        if ( aantal == 0 )
        {
            personen = malloc( sizeof( Persoon ) );
        }
        else
        {
            Persoon *groter = realloc( personen, ( aantal + 1 ) * sizeof( Persoon ) );
            if ( groter == NULL )
            {
                fprintf( stderr, "Geen geheugen meer voor een extra persoon.\n" );
                geefPersonenVrij( personen, aantal );
                return 1;
            }
            personen = groter;
        }

        if ( personen == NULL )
        {
            fprintf( stderr, "Geen geheugen meer voor de eerste persoon.\n" );
            return 1;
        }

        personen[aantal].naam = malloc( strlen( naamInvoer ) + 1 );
        if ( personen[aantal].naam == NULL )
        {
            fprintf( stderr, "Geen geheugen meer voor de naam.\n" );
            geefPersonenVrij( personen, aantal );
            return 1;
        }

        strcpy( personen[aantal].naam, naamInvoer );
        personen[aantal].leeftijd = atoi( leeftijdInvoer );
        aantal++;

        printf( "\nInhoud van de lijst:\n" );
        printPersonen( personen, aantal );
        printf( "\n" );
    }

    printf( "Aantal personen: %d\n", aantal );
    geefPersonenVrij( personen, aantal );

    return 0;
}

/* fgets laat de enter staan, die halen we eraf. */
static void verwijderEnter( char *tekst )
{
    size_t lengte = strlen( tekst );

    while ( lengte > 0 && ( tekst[lengte - 1] == '\n' || tekst[lengte - 1] == '\r' ) )
    {
        tekst[lengte - 1] = '\0';
        lengte--;
    }
}

static void printPersonen( const Persoon *personen, int aantal )
{
    int i;

    for ( i = 0; i < aantal; i++ )
    {
        printf( "  %d. %s, %d jaar\n", i + 1, personen[i].naam, personen[i].leeftijd );
    }
}

static void geefPersonenVrij( Persoon *personen, int aantal )
{
    int i;

    if ( personen == NULL )
    {
        return;
    }

    for ( i = 0; i < aantal; i++ )
    {
        free( personen[i].naam );
    }

    free( personen );
}
