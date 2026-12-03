#include <stdio.h>

/*
Voorbeeld output:

Array 1: 0.7 3.3 0.5 10.3
Array 2: 4.1 1.5 0.5 2.3
Array 3: 4.1 3.3 0.5 10.3
*/

#define ARRAY_SIZE 4

void maxArrays( const float *first, const float *second, float *result, int length );

int main( void )
{
    float array1[ARRAY_SIZE] = { 0.7f, 3.3f, 0.5f, 10.3f };
    float array2[ARRAY_SIZE] = { 4.1f, 1.5f, 0.5f, 2.3f };
    float array3[ARRAY_SIZE] = { 0.0f };
    int i;

    printf( "Array 1: " );
    for ( i = 0; i < ARRAY_SIZE; i++ )
    {
        printf( "%.1f ", array1[i] );
    }
    printf( "\n" );

    printf( "Array 2: " );
    for ( i = 0; i < ARRAY_SIZE; i++ )
    {
        printf( "%.1f ", array2[i] );
    }
    printf( "\n" );

    maxArrays( array1, array2, array3, ARRAY_SIZE );

    printf( "Array 3: " );
    for ( i = 0; i < ARRAY_SIZE; i++ )
    {
        printf( "%.1f ", array3[i] );
    }
    printf( "\n" );

    return 0;
}

void maxArrays( const float *first, const float *second, float *result, int length )
{
    int i;

    for ( i = 0; i < length; i++ )
    {
        if ( first[i] > second[i] )
        {
            result[i] = first[i];
        }
        else
        {
            result[i] = second[i];
        }
    }
}
