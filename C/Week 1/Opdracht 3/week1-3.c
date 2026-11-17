#include <stdio.h>

#include "week1-2.h"

int main( void )
{
    int input;

    while ( 1 )
    {
        printf( "\nVoer een getal in (negatief stopt " );

        if ( scanf( "%d", &input ) != 1 )
        {
            break;
        }

        if ( input < 0 )
        {
            printf( "Je voerde %d in, gestopt\n", input );
            break;
        }

        if ( input == 1 )
        {
            printf( "Je voerde 1 in, patroon\n" );
            print_function( '*' );
            print_function( '-' );
            printf( "\n" );
        }
        else
        {
            printf( "Je voerde %d in, ik print het kwadraad en de kubus:\n", input );
            printf( "%d in het kwadraat = %d, %d in de kubus = %d\n",
                    input, input * input, input, input * input * input );
        }
    }

    return 0;
}
