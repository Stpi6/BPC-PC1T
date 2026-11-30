#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "zapis.h"

// Nacte od uzivatele udaje o nove jizde
void novy_zapis(struct zapis* f)
{
        //  DATUM
        printf("\r\nZadejte cislo aktualniho/dnesniho dne v mesici:  ");

        scanf("%d", &f->datum.den);

        printf("\r\nZadejte cislo aktualniho/dnesniho mesice:  ");

        scanf("%d", &f->datum.mesic);

        printf("\r\nZadejte cislo aktualniho/dnesniho roku:  ");

        scanf("%d", &f->datum.rok);



        //  RIDIC
        printf("\r\nZadejte sve jmeno:  ");
        
        scanf("%32s", f->ridic.jmeno);

        printf("\r\nZadejte sve prijmeni:  ");

        scanf("%32s", f->ridic.prijmeni);

        printf("\r\nZadejte sve ID:  ");

        scanf("%6s", f->ridic.id);



        //  AUTO INFO
        printf("\r\nZadejte SPZ vami pouziteho auta pro zapisovanou jizdu:  ");

        scanf("%8s", f->autoo.auto_spz);

        printf("\r\nZadejte pocet ujetych kolimetru se zapsanym autem za zapisovanou jizdu:  ");
        
        scanf("%d", &f->autoo.najezd);



        //  DOBA LETU..
        printf("\r\nZadejte priblizny zacatek zapisovane jizdy ve formatu XX:XX:  ");

        scanf("%5s", f->doba.zacatek);

        printf("\r\nZadejte priblizny konec zapisovane jizdy ve formatu XX:XX :  ");

        scanf("%5s", f->doba.konec);


        printf("\r\nDekujeme, Vase jizda byla uspesne zapsana a ulozena.\r\n");
}

// Prida jeden zaznam o jizde na konec souboru data/jizdy.csv
void uloz_zapis_do_csv(struct zapis *f)
{
    FILE *kontrola;
    FILE *soubor;
    int prazdny = 1;

    // otevre soubor pro cteni, aby zjistil, jestli uz existuje a neni prazdny
    kontrola = fopen("data/jizdy.csv", "r");

    if(kontrola != NULL)
    {
        fseek(kontrola, 0, SEEK_END);

        if(ftell(kontrola) != 0)        // zjisti velikost souboru; kdyz neni 0, hlavicka uz v nem je
        {
            prazdny = 0;
        }

        fclose(kontrola);
    }

    soubor = fopen("data/jizdy.csv", "a");

    if(soubor == NULL)
    {
        printf("\r\nZapis se nepodarilo ulozit do souboru data/jizdy.csv.\r\n");
        return;
    }

    // u noveho nebo prazdneho souboru zapise nejdriv hlavicku sloupcu
    if(prazdny == 1)
    {
        fprintf(soubor, "den,mesic,rok,jmeno,prijmeni,id,spz,najezd,zacatek,konec\n");
    }

    fprintf(soubor, "%d,%d,%d,%s,%s,%s,%s,%d,%s,%s\n", f->datum.den, f->datum.mesic, f->datum.rok, f->ridic.jmeno, f->ridic.prijmeni, f->ridic.id, f->autoo.auto_spz, f->autoo.najezd, f->doba.zacatek, f->doba.konec);

    fclose(soubor);
}

// Prepise cely soubor data/jizdy.csv podle aktualniho pole zaznamu (smazane radky z idpr uvozuje tabulatorem)
void uloz_upraveny_zapis_do_csv(struct zapis f[], int celkem_radku, int idpr[])
{
    FILE *soubor;

    soubor = fopen("data/jizdy.csv", "w");

    if (soubor == NULL) printf("\r\nZapis se nepodarilo ulozit do souboru data/jizdy.csv.\r\n");

    else
    {
        fprintf(soubor, "den,mesic,rok,jmeno,prijmeni,id,spz,najezd,zacatek,konec\n");

        int e = 0;

        // vypise vsechny radky do souboru a smazane radky odsadi tabulatorem
        for (int u = 0; u < celkem_radku; u++)
        { 
            if (u + 1 == idpr[e])
            {
                fprintf(soubor, "\t%d,%d,%d,%s,%s,%s,%s,%d,%s,%s\n", 
                    f[u].datum.den, 
                    f[u].datum.mesic, 
                    f[u].datum.rok, 
                    f[u].ridic.jmeno, 
                    f[u].ridic.prijmeni, 
                    f[u].ridic.id, 
                    f[u].autoo.auto_spz, 
                    f[u].autoo.najezd, 
                    f[u].doba.zacatek, 
                    f[u].doba.konec);
                
                e++;
            }
            else
            {
                fprintf(soubor, "%d,%d,%d,%s,%s,%s,%s,%d,%s,%s\n", 
                    f[u].datum.den, 
                    f[u].datum.mesic, 
                    f[u].datum.rok, 
                    f[u].ridic.jmeno, 
                    f[u].ridic.prijmeni, 
                    f[u].ridic.id, 
                    f[u].autoo.auto_spz, 
                    f[u].autoo.najezd, 
                    f[u].doba.zacatek, 
                    f[u].doba.konec);
            }
        }

        fclose(soubor);
    }
}
// Prepise znovu cely soubor jizdy.csv i s upravenym zaznamem
