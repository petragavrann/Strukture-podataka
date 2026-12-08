#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAZIV 64

typedef struct Cvor {
    char naziv[MAX_NAZIV];
    struct Cvor* parent;
    struct Cvor* child;
    struct Cvor* sibling;
} Cvor;

Cvor* napraviCvor(const char* naziv, Cvor* parent);
void napraviDirektorij(Cvor* trenutni, const char* naziv);
Cvor* promijeniDirektorij(Cvor* trenutni, const char* naziv);
Cvor* vratiUNadredjeni(Cvor* trenutni);
void ispisiSadrzaj(Cvor* trenutni);
void ispisiPutanju(Cvor* trenutni);
void oslobodiStablo(Cvor* korijen);
void ocistiBuffer(void);

int main(void) {
    Cvor* korijen = napraviCvor("C:", NULL);
    Cvor* trenutni = korijen;
    int izbor = 0;
    char naziv[MAX_NAZIV];

    if (!korijen) {
        printf("Greska pri alokaciji memorije.\n");
        return 1;
    }

    do {
        printf("\nTrenutna putanja: ");
        ispisiPutanju(trenutni);
        printf("\n");

        printf("1 - md (stvori direktorij)\n");
        printf("2 - cd dir (udi u pod-direktorij)\n");
        printf("3 - cd.. (povratak u prethodni direktorij)\n");
        printf("4 - dir (ispis sadrzaja direktorija)\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &izbor) != 1) {
            printf("Neispravan unos.\n");
            ocistiBuffer();
            continue;
        }
        ocistiBuffer();

        switch (izbor) {
        case 1:
            printf("Unesi naziv novog direktorija: ");
            if (scanf("%63s", naziv) == 1) {
                ocistiBuffer();
                napraviDirektorij(trenutni, naziv);
            }
            break;

        case 2:
            printf("Unesi naziv direktorija: ");
            if (scanf("%63s", naziv) == 1) {
                ocistiBuffer();
                trenutni = promijeniDirektorij(trenutni, naziv);
            }
            break;

        case 3:
            trenutni = vratiUNadredjeni(trenutni);
            break;

        case 4:
            ispisiSadrzaj(trenutni);
            break;

        case 5:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Nepoznata opcija, pokusaj ponovno.\n");
            break;
        }
    } while (izbor != 5);

    oslobodiStablo(korijen);
    return 0;
}

Cvor* napraviCvor(const char* naziv, Cvor* parent) {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));
    if (!novi) {
        return NULL;
    }

    strncpy(novi->naziv, naziv, MAX_NAZIV - 1);
    novi->naziv[MAX_NAZIV - 1] = '\0';
    novi->parent = parent;
    novi->child = NULL;
    novi->sibling = NULL;

    return novi;
}

void napraviDirektorij(Cvor* trenutni, const char* naziv) {
    if (!trenutni || strlen(naziv) == 0) {
        return;
    }

    /* Provjera postoji li vec direktorij s istim imenom na istoj razini */
    Cvor* temp = trenutni->child;
    while (temp != NULL) {
        if (strcmp(temp->naziv, naziv) == 0) {
            printf("Direktorij '%s' vec postoji.\n", naziv);
            return;
        }
        temp = temp->sibling;
    }

    Cvor* novi = napraviCvor(naziv, trenutni);
    if (!novi) {
        printf("Greska pri alokaciji memorije za novi direktorij.\n");
        return;
    }

    /* Dodavanje na kraj vezane liste pod-direktorija */
    if (trenutni->child == NULL) {
        trenutni->child = novi;
    }
    else {
        temp = trenutni->child;
        while (temp->sibling != NULL) {
            temp = temp->sibling;
        }
        temp->sibling = novi;
    }

    printf("Direktorij '%s' je kreiran.\n", naziv);
}

Cvor* promijeniDirektorij(Cvor* trenutni, const char* naziv) {
    Cvor* temp = trenutni->child;

    while (temp != NULL) {
        if (strcmp(temp->naziv, naziv) == 0) {
            return temp;
        }
        temp = temp->sibling;
    }

    printf("Direktorij '%s' nije pronaden.\n", naziv);
    return trenutni;
}

Cvor* vratiUNadredjeni(Cvor* trenutni) {
    if (trenutni->parent == NULL) {
        printf("Vec se nalazis u korijenskom direktoriju.\n");
        return trenutni;
    }
    return trenutni->parent;
}

void ispisiSadrzaj(Cvor* trenutni) {
    Cvor* temp = trenutni->child;
    int brojac = 0;

    printf("Sadrzaj direktorija '%s':\n", trenutni->naziv);
    if (temp == NULL) {
        printf("  (prazan direktorij)\n");
        return;
    }

    while (temp != NULL) {
        printf("  <DIR>  %s\n", temp->naziv);
        brojac++;
        temp = temp->sibling;
    }
    printf("Ukupno pod-direktorija: %d\n", brojac);
}

void ispisiPutanju(Cvor* trenutni) {
    if (trenutni == NULL) {
        return;
    }
    if (trenutni->parent != NULL) {
        ispisiPutanju(trenutni->parent);
        printf("/%s", trenutni->naziv);
    }
    else {
        printf("%s", trenutni->naziv);
    }
}

void oslobodiStablo(Cvor* korijen) {
    if (korijen == NULL) {
        return;
    }
    oslobodiStablo(korijen->child);
    oslobodiStablo(korijen->sibling);
    free(korijen);
}

void ocistiBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
