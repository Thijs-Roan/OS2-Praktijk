#include <stdio.h>

void print_function( char letter );

int main( void )
{
    char star = '*';
    char dash = '-';
    int ctr;

    for ( ctr = 0; ctr < 10; ctr++ )
    {
        print_function( star );
        print_function( dash );
        printf( "\n" );
    }

    return 0;
}

void print_function( char letter )
{
    int ctr;

    for ( ctr = 0; ctr < 9; ctr++ )
    {
        printf( "%c", letter );
    }
}
