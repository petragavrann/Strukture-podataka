#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAZIV 64
#define MAX_DATOTEKA 64
#define MAX_DATUM 16

typedef struct Artikl {
    char naziv[MAX_NAZIV];
    int kolicina;
    double cijena;
    struct Artikl* next;
} Artikl;

typedef struct Racun {
    char datum[MAX_DATUM];
    Artikl* artikli;
    struct Racun* next;
} Racun;

Artikl* kreirajArtikl(const char* naziv, int kolicina, double cijena);
Artikl* ubaciArtiklSortirano(Artikl* head, const char* naziv, int kolicina, double cijena);
Racun* kreirajRacun(const char* datum);
Racun* ubaciRacunSortirano(Racun* head, Racun* novi);
Racun* ucitajRacunIzDatoteke(const char* imeDatoteke);
Racun* ucitajSveRacune(const char* popisDatoteka);
void ispisRacuna(const Racun* head);
void pretraziArtiklURazdoblju(const Racun* head, const char* trazeniArtikl, const char* datumOd, const char* datumDo);
void oslobodiArtikle(Artikl* head);
void oslobodiRacune(Racun* head);

int main(void) {
    Racun* listaRacuna = ucitajSveRacune("racuni.txt");
    if (listaRacuna == NULL) {
        printf("Nije ucitana nijedna datoteka ili je lista prazna.\n");
        return 1;
    }

    ispisRacuna(listaRacuna);

    char trazeniArtikl[MAX_NAZIV];
    char datumOd[MAX_DATUM];
    char datumDo[MAX_DATUM];

    printf("\n--- Upit za artikl ---\n");
    printf("Unesite naziv artikla: ");
    scanf(" %63[^\n]", trazeniArtikl);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf(" %15s", datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf(" %15s", datumDo);

    pretraziArtiklURazdoblju(listaRacuna, trazeniArtikl, datumOd, datumDo);

    oslobodiRacune(listaRacuna);
    return 0;
}

Artikl* kreirajArtikl(const char* naziv, int kolicina, double cijena) {
    Artikl* novi = (Artikl*)malloc(sizeof(Artikl));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije za artikl.\n");
        exit(1);
    }
    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->next = NULL;
    return novi;
}

// Sortiranje uzlazno po nazivu artikla
Artikl* ubaciArtiklSortirano(Artikl* head, const char* naziv, int kolicina, double cijena) {
    Artikl* novi = kreirajArtikl(naziv, kolicina, cijena);

    if (head == NULL || strcmp(naziv, head->naziv) < 0) {
        novi->next = head;
        return novi;
    }

    Artikl* tren = head;
    while (tren->next != NULL && strcmp(tren->next->naziv, naziv) < 0) {
        tren = tren->next;
    }

    novi->next = tren->next;
    tren->next = novi;
    return head;
}

Racun* kreirajRacun(const char* datum) {
    Racun* novi = (Racun*)malloc(sizeof(Racun));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije za racun.\n");
        exit(1);
    }
    strcpy(novi->datum, datum);
    novi->artikli = NULL;
    novi->next = NULL;
    return novi;
}

// Sortiranje uzlazno po datumu (YYYY-MM-DD)
Racun* ubaciRacunSortirano(Racun* head, Racun* novi) {
    if (head == NULL || strcmp(novi->datum, head->datum) < 0) {
        novi->next = head;
        return novi;
    }

    Racun* tren = head;
    while (tren->next != NULL && strcmp(tren->next->datum, novi->datum) < 0) {
        tren = tren->next;
    }

    novi->next = tren->next;
    tren->next = novi;
    return head;
}

Racun* ucitajRacunIzDatoteke(const char* imeDatoteke) {
    FILE* fp = fopen(imeDatoteke, "r");
    if (fp == NULL) {
        printf("Ne mogu otvoriti datoteku racuna: %s\n", imeDatoteke);
        return NULL;
    }

    char datum[MAX_DATUM];
    if (fscanf(fp, " %15s", datum) != 1) {
        printf("Datoteka %s je prazna ili nema ispravan datum.\n", imeDatoteke);
        fclose(fp);
        return NULL;
    }

    Racun* racun = kreirajRacun(datum);

    char naziv[MAX_NAZIV];
    int kolicina;
    double cijena;

    while (fscanf(fp, " %63[^,], %d, %lf", naziv, &kolicina, &cijena) == 3) {
        racun->artikli = ubaciArtiklSortirano(racun->artikli, naziv, kolicina, cijena);
    }

    fclose(fp);
    return racun;
}

Racun* ucitajSveRacune(const char* popisDatoteka) {
    FILE* fp = fopen(popisDatoteka, "r");
    if (fp == NULL) {
        printf("Ne mogu otvoriti datoteku %s\n", popisDatoteka);
        return NULL;
    }

    Racun* head = NULL;
    char imeDatoteke[MAX_DATOTEKA];

    while (fscanf(fp, " %63s", imeDatoteke) == 1) {
        Racun* noviRacun = ucitajRacunIzDatoteke(imeDatoteke);
        if (noviRacun != NULL) {
            head = ubaciRacunSortirano(head, noviRacun);
        }
    }

    fclose(fp);
    return head;
}

void ispisRacuna(const Racun* head) {
    const Racun* r = head;
    printf("\n=== SORTIRANI RACUNI ===\n");
    while (r != NULL) {
        printf("Datum: %s\n", r->datum);
        const Artikl* a = r->artikli;
        while (a != NULL) {
            printf("  - %-15s | kolicina: %d | cijena: %.2f\n", a->naziv, a->kolicina, a->cijena);
            a = a->next;
        }
        r = r->next;
    }
}

void pretraziArtiklURazdoblju(const Racun* head, const char* trazeniArtikl, const char* datumOd, const char* datumDo) {
    int ukupnaKolicina = 0;
    double ukupnoPotroseno = 0.0;

    const Racun* r = head;
    while (r != NULL) {
        if (strcmp(r->datum, datumOd) >= 0 && strcmp(r->datum, datumDo) <= 0) {
            const Artikl* a = r->artikli;
            while (a != NULL) {
                if (strcmp(a->naziv, trazeniArtikl) == 0) {
                    ukupnaKolicina += a->kolicina;
                    ukupnoPotroseno += a->kolicina * a->cijena;
                }
                a = a->next;
            }
        }
        r = r->next;
    }

    printf("\nRezultat za '%s' u razdoblju od %s do %s:\n", trazeniArtikl, datumOd, datumDo);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f\n", ukupnoPotroseno);
}

void oslobodiArtikle(Artikl* head) {
    while (head != NULL) {
        Artikl* temp = head;
        head = head->next;
        free(temp);
    }
}

void oslobodiRacune(Racun* head) {
    while (head != NULL) {
        Racun* temp = head;
        head = head->next;
        oslobodiArtikle(temp->artikli);
        free(temp);
    }
}

