#include <stdio.h>

#define PI 3.14159265f

void calculate( float diameter, float *circumference );

int main( void )
{
    float diameter;
    float circumference = 0.0f;
    float *circumference_ptr = &circumference;

    printf( "Voer de diameter van de cirkel in" );

    if ( scanf( "%f", &diameter ) != 1 )
    {
        printf( "Dat is geen geldig getal :(\n" );
        return 1;
    }

    calculate( diameter, circumference_ptr );

    printf( "De omtrek van een cirkel met diameter %.2f is %.2f !\n",
            diameter, circumference );

    return 0;
}

void calculate( float diameter, float *circumference )
{
    *circumference = PI * diameter;
}
