#include <stdio.h>

/*
Voorbeeld output:

Student 1
Naam: Thijs Jansen
Leeftijd: 19
Naam opleiding: Informatica
Instroomjaar: 2024
Student 2
Naam: Roan de Vries
Leeftijd: 20
Naam opleiding: HBO-ICT
Instroomjaar: 2025
Student 3
Naam: Jan Smit
Leeftijd: 18
Naam opleiding: Technische Informatica
Instroomjaar: 2024

Ingevulde studenten:
Student 1: Thijs Jansen, 19 jaar, Informatica van 2024
Student 2: Roan de Vries, 20 jaar, HBO-ICT van 2025
Student 3: Jan Smit, 18 jaar, Technische Informatica van 2024
*/

#define AMOUNT 3
#define NAME_LENGTH 50
#define STUDY_LENGTH 50

struct opleiding
{
    char naamOpleiding[STUDY_LENGTH];
    int instroomJaar;
};

struct student
{
    char naam[NAME_LENGTH];
    int leeftijd;
    struct opleiding opleiding;
};

int main( void )
{
    struct student students[AMOUNT];
    int i;

    for ( i = 0; i < AMOUNT; i++ )
    {
        printf( "\nStudent %d\n", i + 1 );

        printf( "Naam: " );
        if ( scanf( " %49[^\n]", students[i].naam ) != 1 )
        {
            return 1;
        }

        printf( "Leeftijd: " );
        if ( scanf( "%d", &students[i].leeftijd ) != 1 )
        {
            return 1;
        }

        printf( "Naam opleiding: " );
        if ( scanf( " %49[^\n]", students[i].opleiding.naamOpleiding ) != 1 )
        {
            return 1;
        }

        printf( "Instroomjaar: " );
        if ( scanf( "%d", &students[i].opleiding.instroomJaar ) != 1 )
        {
            return 1;
        }
    }

    printf( "\nIngevulde studenten:\n" );

    for ( i = 0; i < AMOUNT; i++ )
    {
        printf( "Student %d: %s, %d jaar, %s (instroom %d)\n",
                i + 1,
                students[i].naam,
                students[i].leeftijd,
                students[i].opleiding.naamOpleiding,
                students[i].opleiding.instroomJaar );
    }

    return 0;
}
