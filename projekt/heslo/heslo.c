#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "heslo.h"

int zkouska_delky(char zk[])
{
    int x = 0;

    while(zk[x] != '\0')
    {
        x++;

    }

    if(x < 8) return 0;

    else return x;
}
// return x - splnuje           return 0 - nesplnuje 

int kontrola_pozadavku_hesla(char kon_heslo[])
{
        int cislo = 0;

        int velke_pismeno = 0;

        int specialni_znak = 0;

        int delka = zkouska_delky(kon_heslo);

        for(int i = 0; i < delka; i++)
        {
            if(specialni_znak != 1 &&((kon_heslo[i] >= '!' && kon_heslo[i] <= '/') || (kon_heslo[i] >= ':' && kon_heslo[i] <= '@') || (kon_heslo[i] >= '[' && kon_heslo[i] <= 96) || (kon_heslo[i] >= 123 && kon_heslo[i] <= 126)))
            {
                specialni_znak = 1;
            }

            if(cislo != 1 && isdigit(kon_heslo[i]) > 0)
            {
                cislo = 1;
            }

            if(velke_pismeno != 1 && (kon_heslo[i] >= 'A' && kon_heslo[i] <= 'Z'))
            {
                velke_pismeno = 1;
            }
        }

        if(specialni_znak > 0 && cislo > 0 && velke_pismeno > 0) 
        {
            return 1;

        }
        else return 0;

}
// return 1 - splnuje           return 0 - nesplnuje

void ulozeni_hesla(char zapsane[], char ulozene[])
{
    strcpy(ulozene, zapsane);
}
// ulozi napsane heslo do ulozene_heslo[]

void uloz_heslo_do_souboru(char ulozene[])
{
    FILE *soubor;

    soubor = fopen("data/heslo.txt", "w");

    if(soubor == NULL)
    {
        printf("\r\nHeslo se nepodarilo ulozit do souboru data/heslo.txt.\r\n");

        return;
    }

    fprintf(soubor, "%s\n", ulozene);

    fclose(soubor);
}
// zapise nastavene heslo do souboru heslo.txt

int nacti_heslo_ze_souboru(char ulozene[])
{
    FILE *soubor;

    soubor = fopen("data/heslo.txt", "r");

    if(soubor == NULL) return 0;

    if(fscanf(soubor, "%32s", ulozene) != 1)
    {
        fclose(soubor);

        return 0;
    }

    fclose(soubor);

    return 1;
}
// nacte heslo ze souboru pokud uz nejake existuje (1 = nacteno, 0 = neni)

int prihlaseni(char ulozene[])
{
    char zadane[33];

    while(1)
    {
        printf("\r\nZadejte heslo (Pro konec zadejte 6): ");

        scanf("%32s", zadane);

        if(zadane[0] == '6' && zadane[1] == '\0') return 0;

        if(strcmp(zadane, ulozene) == 0) return 1;

        printf("\r\nNespravne heslo.\r\n");
    }
}
// pta se na heslo dokud neni spravne nebo dokud uzivatel nezada 6 pro ukonceni
