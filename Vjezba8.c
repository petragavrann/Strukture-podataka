#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Cvor {
    int vrijednost;
    struct Cvor* lijevo;
    struct Cvor* desno;
} Cvor;

Cvor* stvori_cvor(int vrijednost) {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije.\n");
        exit(1);
    }
    novi->vrijednost = vrijednost;
    novi->lijevo = NULL;
    novi->desno = NULL;
    return novi;
}

Cvor* ubaci(Cvor* korijen, int vrijednost) {
    if (korijen == NULL) {
        return stvori_cvor(vrijednost);
    }

    if (vrijednost < korijen->vrijednost) {
        korijen->lijevo = ubaci(korijen->lijevo, vrijednost);
    }
    else if (vrijednost > korijen->vrijednost) {
        korijen->desno = ubaci(korijen->desno, vrijednost);
    }
    else {
        printf("Element %d vec postoji u stablu.\n", vrijednost);
    }

    return korijen;
}

Cvor* pronadji(Cvor* korijen, int vrijednost) {
    if (korijen == NULL || korijen->vrijednost == vrijednost) {
        return korijen;
    }

    if (vrijednost < korijen->vrijednost) {
        return pronadji(korijen->lijevo, vrijednost);
    }
    else {
        return pronadji(korijen->desno, vrijednost);
    }
}

Cvor* pronadji_min(Cvor* korijen) {
    Cvor* trenutni = korijen;
    while (trenutni != NULL && trenutni->lijevo != NULL) {
        trenutni = trenutni->lijevo;
    }
    return trenutni;
}

Cvor* obrisi(Cvor* korijen, int vrijednost, int* obrisano) {
    if (korijen == NULL) {
        return NULL;
    }

    if (vrijednost < korijen->vrijednost) {
        korijen->lijevo = obrisi(korijen->lijevo, vrijednost, obrisano);
    }
    else if (vrijednost > korijen->vrijednost) {
        korijen->desno = obrisi(korijen->desno, vrijednost, obrisano);
    }
    else {
        *obrisano = 1;

        /* Slucaj 1: nema djece ili ima samo jedno dijete */
        if (korijen->lijevo == NULL) {
            Cvor* temp = korijen->desno;
            free(korijen);
            return temp;
        }
        else if (korijen->desno == NULL) {
            Cvor* temp = korijen->lijevo;
            free(korijen);
            return temp;
        }

        /* Slucaj 2: ima oba djeteta - mijenjamo s najmanjim u desnom podstablu */
        Cvor* nasljednik = pronadji_min(korijen->desno);
        korijen->vrijednost = nasljednik->vrijednost;
        korijen->desno = obrisi(korijen->desno, nasljednik->vrijednost, obrisano);
    }

    return korijen;
}

void ispisi_inorder(Cvor* korijen) {
    if (korijen == NULL) {
        return;
    }
    ispisi_inorder(korijen->lijevo);
    printf("%d ", korijen->vrijednost);
    ispisi_inorder(korijen->desno);
}

void ispisi_preorder(Cvor* korijen) {
    if (korijen == NULL) {
        return;
    }
    printf("%d ", korijen->vrijednost);
    ispisi_preorder(korijen->lijevo);
    ispisi_preorder(korijen->desno);
}

void ispisi_postorder(Cvor* korijen) {
    if (korijen == NULL) {
        return;
    }
    ispisi_postorder(korijen->lijevo);
    ispisi_postorder(korijen->desno);
    printf("%d ", korijen->vrijednost);
}

int broj_cvorova(Cvor* korijen) {
    if (korijen == NULL) {
        return 0;
    }
    return 1 + broj_cvorova(korijen->lijevo) + broj_cvorova(korijen->desno);
}

void ispisi_level_order(Cvor* korijen) {
    if (korijen == NULL) {
        printf("Stablo je prazno.");
        return;
    }

    int n = broj_cvorova(korijen);
    Cvor** red = (Cvor**)malloc((size_t)n * sizeof(Cvor*));
    if (red == NULL) {
        printf("Greska pri alokaciji memorije za red.");
        return;
    }

    int pocetak = 0;
    int kraj = 0;
    red[kraj++] = korijen;

    while (pocetak < kraj) {
        Cvor* trenutni = red[pocetak++];
        printf("%d ", trenutni->vrijednost);

        if (trenutni->lijevo != NULL) {
            red[kraj++] = trenutni->lijevo;
        }
        if (trenutni->desno != NULL) {
            red[kraj++] = trenutni->desno;
        }
    }

    free(red);
}

void oslobodi_stablo(Cvor* korijen) {
    if (korijen == NULL) {
        return;
    }
    oslobodi_stablo(korijen->lijevo);
    oslobodi_stablo(korijen->desno);
    free(korijen);
}

void ispisi_izbornik(void) {
    printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
    printf("1. Unos novog elementa\n");
    printf("2. Pretraga elementa\n");
    printf("3. Brisanje elementa\n");
    printf("4. Ispis (inorder, preorder, postorder, level order)\n");
    printf("0. Izlaz\n");
    printf("Odabir: ");
}

int main(void) {
    Cvor* korijen = NULL;
    int izbor = -1;
    int vrijednost;

    while (izbor != 0) {
        ispisi_izbornik();
        if (scanf("%d", &izbor) != 1) {
            printf("Neispravan unos.\n");
            while (getchar() != '\n') {
                ;
            }
            izbor = -1;
            continue;
        }

        switch (izbor) {
        case 1:
            printf("Unesi vrijednost: ");
            if (scanf("%d", &vrijednost) == 1) {
                korijen = ubaci(korijen, vrijednost);
            }
            else {
                printf("Neispravan unos.\n");
                while (getchar() != '\n') {
                    ;
                }
            }
            break;

        case 2:
            printf("Unesi vrijednost za pretragu: ");
            if (scanf("%d", &vrijednost) == 1) {
                if (pronadji(korijen, vrijednost) != NULL) {
                    printf("Element %d je pronadjen u stablu.\n", vrijednost);
                }
                else {
                    printf("Element %d nije pronadjen.\n", vrijednost);
                }
            }
            else {
                printf("Neispravan unos.\n");
                while (getchar() != '\n') {
                    ;
                }
            }
            break;

        case 3:
            printf("Unesi vrijednost za brisanje: ");
            if (scanf("%d", &vrijednost) == 1) {
                int obrisano = 0;
                korijen = obrisi(korijen, vrijednost, &obrisano);
                if (obrisano) {
                    printf("Element %d je obrisan.\n", vrijednost);
                }
                else {
                    printf("Element %d nije pronadjen.\n", vrijednost);
                }
            }
            else {
                printf("Neispravan unos.\n");
                while (getchar() != '\n') {
                    ;
                }
            }
            break;

        case 4:
            if (korijen == NULL) {
                printf("Stablo je prazno.\n");
            }
            else {
                printf("Inorder:     ");
                ispisi_inorder(korijen);
                printf("\nPreorder:    ");
                ispisi_preorder(korijen);
                printf("\nPostorder:   ");
                ispisi_postorder(korijen);
                printf("\nLevel order: ");
                ispisi_level_order(korijen);
                printf("\n");
            }
            break;

        case 0:
            oslobodi_stablo(korijen);
            korijen = NULL;
            printf("Kraj programa.\n");
            break;

        default:
            printf("Nepostojeca opcija.\n");
            break;
        }
    }

    return 0;
}