#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "zapis/zapis.h"
#include "heslo/heslo.h"
#include "pomocne/pomocne.h"
#include "vypis/vypis.h"
#include "uprava/uprava.h"
#include "mazani/mazani.h"

// Polozky v hlavnim menu
enum menu { NOVY_ZAPIS = 1, UPRAVIT_ZAPIS, SMAZAT_ZAPIS, VYPSAT_ZAPISY, NASTAVIT_HESLO, KONEC };

int main()
{
    char heslo[33] = {0};

    char ulozene_heslo[33] = {0};

    enum menu vybrano;

    int i = 0;

    int id_struct_pole = 0; // pomocna promena pro pocet zaznamu v poli struktur

    long zacatek_dat = 0;

    int id_prazdnych_radku[100] = {0};

    int pocet_prazdnych_radku = 0;

    struct zapis jizda[100] = {0};

    // Zjisti jestli uz existuje ulozene heslo a kdyztak zavola prihlaseni
    if(nacti_heslo_ze_souboru(ulozene_heslo) == 1)
    {
        if(prihlaseni(ulozene_heslo) == 0) return 0;
    }

    // Spocita radky a nacte jizdy ze souboru hned po zapnuti
    spocitej_radky(&pocet_prazdnych_radku,&id_struct_pole,id_prazdnych_radku,&zacatek_dat);

    if (id_struct_pole == -3)
    {
        printf("\r\nNeco se pokazilo :( Data ze souboru se nepodarilo nacist. Zadejte cokoliv a stisknet ENTER pro ukonceni programu\r\n\n");
        scanf("%32s", jizda->ridic.jmeno);
        return 300;
    }
    else
    {
        nacteni_zaznamu(jizda, id_struct_pole, id_prazdnych_radku);
    }

        //id_struct_pole = nacti_zapisy_z_csv(jizda); ZMENA CO SE ZRUSILA MERGENUTIM
    

    while(1)
    {
        printf("\r\nMENU\r\n\n1 - Novy zapis\r\n2 - Upravit stavajici zapis\r\n3 - Smazat zapis\r\n4 - Vypsat zapis/y\r\n5 - Nastavit heslo\r\n6 - Konec\r\n\n");

        // nacteni volby pres funkci aby se to nezacyklilo kdyz nekdo zada pismeno misto cisla
        vybrano = (enum menu)nacti_cislo();

        //if(isdigit(vybrano_menu) > 0)
        //{ ZJISTIT KDE JE CHYBA
        
        // CHYBA PRI ZADANI CISEL MISTO PISMEN
        
            switch (vybrano) {

        // Novy zapis a jeho ulozeni do souboru
            case NOVY_ZAPIS:
                system("cls");
                novy_zapis(&jizda[id_struct_pole]);
                uloz_zapis_do_csv(&jizda[id_struct_pole]);

                // printf("\r\nDatum: %d.%d.%d\r\nJmeno ridice: %s\r\nPrijmeni ridice: %s\r\nID ridice: %s\r\nSPZ auta: %s\r\nNajezd auta: %d\r\nDoba jizdy: %s - %s", jizda[id_struct_pole].datum.den, jizda[id_struct_pole].datum.mesic, jizda[id_struct_pole].datum.rok, jizda[id_struct_pole].ridic.jmeno, jizda[id_struct_pole].ridic.prijmeni, jizda[id_struct_pole].ridic.id, jizda[id_struct_pole].autoo.auto_spz, jizda[id_struct_pole].autoo.najezd, jizda[id_struct_pole].doba.zacatek, jizda[id_struct_pole].doba.konec);

                id_struct_pole++;

            break;


        // Upravit stavajici zapis - vypise jmeno a datum u kazdeho zapisu pro lepsi orientaci
            case UPRAVIT_ZAPIS:
                system("cls");

                printf("Upravit je mozne nasledujici zapisy: \r\n");
                
                spocitej_radky(&pocet_prazdnych_radku,&id_struct_pole,id_prazdnych_radku,&zacatek_dat);

                nacteni_zaznamu(jizda, id_struct_pole, id_prazdnych_radku);

                vypis_zaznamy(id_struct_pole, jizda, id_prazdnych_radku);

                printf("\r\nZadejte cislo zapisu, ktery chcete upravit: \r\n");

                i = nacti_cislo();

                // kontrola jestli zadane cislo vubec existuje v poli
                if (i < 1 || i > id_struct_pole)
                {
                    printf("\r\nNevybrali jste spravnou moznost. Budete presmerovani do menu.\r\n");
                }
                // zkontroluje jestli radek neni smazany a pak ho upravi
                else if(kontrola_obsahu_zapisu(pocet_prazdnych_radku, i, id_prazdnych_radku) == 1)
                {
                    i = i - 1;
                    upraveni_zaznamu(&jizda[i]);
                    uloz_upraveny_zapis_do_csv(jizda, id_struct_pole, id_prazdnych_radku);
                }

                i = 0;
            break;


        // Smazat zapis podle vybraneho cisla
            case SMAZAT_ZAPIS:
                system("cls");

                printf("Smazat je mozne nasledujici zapisy: \r\n");

                spocitej_radky(&pocet_prazdnych_radku,&id_struct_pole,id_prazdnych_radku,&zacatek_dat);

                nacteni_zaznamu(jizda, id_struct_pole, id_prazdnych_radku);

                vypis_zaznamy(id_struct_pole, jizda, id_prazdnych_radku);

                printf("Zadejte cislo zapisu, ktery chcete smazat:  ");

                i = nacti_cislo();

                // kontrola jestli je cislo v rozsahu a jestli uz neni zapis smazany
                if (i < 1 || i > id_struct_pole)
                {
                    printf("\r\nNevybrali jste spravnou moznost. Budete presmerovani do menu.\r\n");
                }
                else if (kontrola_obsahu_zapisu(pocet_prazdnych_radku, i, id_prazdnych_radku) == 1)
                {
                    smazani_zapisu(jizda, id_struct_pole, id_prazdnych_radku, i, pocet_prazdnych_radku);
                }

                i = 0;
            break;


        // Vypsat zapisy a moznost zobrazit podrobnosti k vybranemu zapisu
            case VYPSAT_ZAPISY:
                system("cls");

                spocitej_radky(&pocet_prazdnych_radku,&id_struct_pole,id_prazdnych_radku,&zacatek_dat);

                nacteni_zaznamu(jizda, id_struct_pole, id_prazdnych_radku);

                vypis_zaznamy(id_struct_pole, jizda, id_prazdnych_radku);

                printf("\r\nChcete blizsi informace o nejakem ze zapisu?\r\nANO - 1\r\nNE - 0\r\n\n     ");

                i = nacti_cislo();

                if(i == 1)
                {
                    printf("\r\nVyberte cislo zaznamu:  ");

                    i = nacti_cislo();

                    // ohlidani aby neslo zadat 0 nebo cislo mimo pole
                    if(i < 1 || i > id_struct_pole)
                    {
                        printf("\r\nNevybrali jste spravnou moznost. Budete presmerovani do menu.\r\n");
                    }
                    else if (kontrola_obsahu_zapisu(pocet_prazdnych_radku, i, id_prazdnych_radku) == 1)
                    {
                        i = i - 1;

                        printf("\r\nDetail zaznamu cislo: %d\r\n\nDatum - %d.%d.%d\r\nCas - od %s do %s\r\nRidic - %s %s (ID: %s)\r\nAuto - SPZ: %s\r\n     - Najezd: %d\r\n", i + 1, jizda[i].datum.den, jizda[i].datum.mesic, jizda[i].datum.rok, jizda[i].doba.zacatek, jizda[i].doba.konec, jizda[i].ridic.jmeno, jizda[i].ridic.prijmeni, jizda[i].ridic.id, jizda[i].autoo.auto_spz, jizda[i].autoo.najezd);
                    }
                }

                i = 0;

            break;


        // Nastavit heslo
            case NASTAVIT_HESLO:
            system("cls");
            while (1)
            {
        
            //smazani terminalu

                printf("Zadejte silne heslo - pozadavky: \r\nminimalne 8 a maximalne 32 znaku\r\nminimalne 1 velke pismeno\r\nminimalne 1 cislo\r\nminimalne 1 specialni znak\r\n(Pro navrat zpet do MENU zadejte 6)\r\n\nMoje heslo: ");

                scanf("%32s", heslo);
                vycisti_vstup();
            
                if(zkouska_delky(heslo) == 0 && heslo[0] == '6' && heslo[1] == '\0') break;
            
                else if(zkouska_delky(heslo) == 0) printf("\r\nHeslo je moc kratke.\r\n");            

                else
                {
                    if(kontrola_pozadavku_hesla(heslo) == 1) 
                    {
                        printf("\r\nHeslo bylo nastaveno a ulozeno\r\n");

                        ulozeni_hesla(heslo, ulozene_heslo);

                        uloz_heslo_do_souboru(ulozene_heslo);

                        //printf("\r\n%s\r\n", ulozene_heslo); PRO KONTROLU 

                        break;
                    }
                    else printf("\r\nHeslo nesplnuje pozadavky.\r\n");

                }

            }
            break;


        //Konec
            case KONEC:
            
            return 6;

            default:

            printf("Vyberte jednu z nabizenych moznosti.\r\n");

            break;
            

        }
    
    //}

    //else printf("Vyberte jednu z nabizenych moznosti  %s", vybrano_menu);

        
    }

   return 0;
}
