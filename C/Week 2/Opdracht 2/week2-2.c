#include <stdio.h>
#include <string.h>

/*
Voorbeeld output:

Voer een zin in Hallo Marieke
De zin "Hallo Marieke" heeft 13 tekens.
*/

#define MAX_LENGTH 256

int main( void )
{
    char sentence[MAX_LENGTH];
    size_t length;

    printf( "Voer een zin in " );

    if ( fgets( sentence, sizeof( sentence ), stdin ) == NULL )
    {
        printf( "geen input\n" );
        return 1;
    }

    length = strlen( sentence );

    if ( length > 0 && sentence[length - 1] == '\n' )
    {
        sentence[length - 1] = '\0';
        length--;
    }

    printf( "De zin \"%s\" heeft %zu tekens.\n", sentence, length );

    return 0;
}
