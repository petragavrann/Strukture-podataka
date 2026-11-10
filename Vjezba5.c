#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Definiranje strukture stoga preko vezane liste
struct Stack;
typedef struct Stack* Position;
typedef struct Stack {
    int broj;
    Position next;
} stack;

// Deklaracije funkcija
int Push(Position head, int x);
int Pop(Position head);
int Izracunaj(Position head, char op);
int IzracunajPostfixIzraz(Position head, const char* nazivDatoteke);

int main() {
    // Inicijalizacija glave stoga
    stack head = { .broj = 0, .next = NULL };

    // Poziv funkcije koja otvara datoteku, čita podatke i računa rezultat
    if (IzracunajPostfixIzraz(&head, "izraz.txt") == 0) {
        printf("Uspješno izračunato.\n");
    }

    return 0;
}

// Funkcija za dodavanje na vrh stoga
int Push(Position head, int x) {
    Position newP = (Position)malloc(sizeof(stack));
    if (!newP) {
        printf("Greška pri alokaciji memorije!\n");
        return -1;
    }

    newP->broj = x;
    newP->next = head->next;
    head->next = newP;

    return 0;
}

// Funkcija za skidanje s vrha stoga i vraćanje vrijednosti
int Pop(Position head) {
    if (head->next == NULL) {
        printf("Greška: Stog je prazan!\n");
        return -1;
    }

    Position temp = head->next;
    int x = temp->broj;

    head->next = temp->next;
    free(temp);

    return x;
}

// Pomoćna funkcija za izvršavanje matematičke operacije
int Izracunaj(Position head, char op) {
    int operand2 = Pop(head);
    int operand1 = Pop(head);
    int rezultat = 0;

    switch (op) {
    case '+':
        rezultat = operand1 + operand2;
        break;
    case '-':
        rezultat = operand1 - operand2;
        break;
    case '*':
        rezultat = operand1 * operand2;
        break;
    case '/':
        if (operand2 == 0) {
            printf("Greška: Dijeljenje s nulom!\n");
            return -1;
        }
        rezultat = operand1 / operand2;
        break;
    default:
        printf("Nepoznata operacija: %c\n", op);
        return -1;
    }

    // Push rezultata natrag na stog
    Push(head, rezultat);
    return 0;
}

// Glavna funkcija za čitanje datoteke i obradu postfiks izraza
int IzracunajPostfixIzraz(Position head, const char* nazivDatoteke) {
    FILE* datoteka = fopen(nazivDatoteke, "r");
    if (!datoteka) {
        printf("Ne mogu otvoriti datoteku %s!\n", nazivDatoteke);
        return -1;
    }

    char buffer[256];
    // Čitamo element po element
    while (fscanf(datoteka, "%s", buffer) == 1) {


        int jeBroj = 1;
        int pocetak = 0;
        if (buffer[0] == '-' && isdigit(buffer[1])) {
            pocetak = 1;
        }
        for (int i = pocetak; buffer[i] != '\0'; i++) {
            if (!isdigit(buffer[i])) {
                jeBroj = 0;
                break;
            }
        }

        if (jeBroj) {
            int vrijednost = atoi(buffer);
            Push(head, vrijednost);
        }

        else if (buffer[0] == '+' || buffer[0] == '-' || buffer[0] == '*' || buffer[0] == '/') {
            if (buffer[1] == '\0') {
                Izracunaj(head, buffer[0]);
            }
            else {

                printf("Krivi unos: %s\n", buffer);
                fclose(datoteka);
                // Oslobađanje preostalog stoga
                while (head->next != NULL) {
                    Pop(head);
                }
                return -1;
            }
        }
        else {

            printf("Krivi unos: %s\n", buffer);
            fclose(datoteka);
            while (head->next != NULL) {
                Pop(head);
            }
            return -1;
        }
    }

    fclose(datoteka);


    if (head->next != NULL && head->next->next == NULL) {
        int konacniRezultat = Pop(head);
        printf("Konačni rezultat postfiks izraza je: %d\n", konacniRezultat);
    }
    else {
        printf("Greška u izrazu: stog ima previše ili premalo elemenata na kraju.\n");
        return -1;
    }

    return 0;
}

