#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// Definisanje strukture za polinom
typedef struct Poly* Position;
typedef struct Poly {
    int coeff;
    int pow; 
    Position next;
} polynom;

// Funkcija za kreiranje i ubacivanje na početak ili sortirano
Position createNode(int coeff, int pow) {
    Position newNode = (Position)malloc(sizeof(polynom));
    if (!newNode) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }
    newNode->coeff = coeff;
    newNode->pow = pow;
    newNode->next = NULL;
    return newNode;
}

// Funkcija za sortirano umetanje polinoma
int insertSorted(Position head, int coeff, int pow) {
   
    if (coeff == 0) return 0;

    Position newPoly = createNode(coeff, pow);
    if (!newPoly) return -1;

    Position q = head;

    while (q->next != NULL && q->next->pow > pow) {
        q = q->next;
    }

    if (q->next != NULL && q->next->pow == pow) {
        q->next->coeff += coeff;
        free(newPoly);
    }
    else {
        newPoly->next = q->next;
        q->next = newPoly;
    }
    return 0;
}

// Funkcija za čitanje polinoma iz datoteke
int readPolyFromFile(Position head, const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("Nemoguce otvoriti datoteku: %s\n", filename);
        return -1;
    }

    int c, p;

    while (fscanf(fp, "%d %d", &c, &p) == 2) {
        insertSorted(head, c, p);
    }

    fclose(fp);
    return 0;
}

// Funkcija za ispis polinoma
void printPoly(Position head) {
    Position p = head->next;
    if (!p) {
        printf("0\n");
        return;
    }
    while (p != NULL) {
        if (p->coeff > 0 && p != head->next) printf(" + ");
        else if (p->coeff < 0) printf(" - ");

        printf("%d", abs(p->coeff));
        if (p->pow > 0) {
            printf("x");
            if (p->pow > 1) printf("^%d", p->pow);
        }
        p = p->next;
    }
    printf("\n");
}

// Zbrajanje polinoma: P3 = P1 + P2
Position addPolynomials(Position P1, Position P2) {
    Position headRes = createNode(0, 0);

    Position p = P1->next;
    while (p != NULL) {
        insertSorted(headRes, p->coeff, p->pow);
        p = p->next;
    }

    p = P2->next;
    while (p != NULL) {
        insertSorted(headRes, p->coeff, p->pow);
        p = p->next;
    }

    return headRes;
}

// Množenje polinoma: P3 = P1 * P2
Position multiplyPolynomials(Position P1, Position P2) {
    Position headRes = createNode(0, 0);

    Position p1 = P1->next;
    while (p1 != NULL) {
        Position p2 = P2->next;
        while (p2 != NULL) {
            int newCoeff = p1->coeff * p2->coeff;
            int newPow = p1->pow + p2->pow;
            insertSorted(headRes, newCoeff, newPow);
            p2 = p2->next;
        }
        p1 = p1->next;
    }

    return headRes;
}

int main() {
    // Inicijalizacija pokazivača
    polynom head1 = { .coeff = 0, .pow = 0, .next = NULL };
    polynom head2 = { .coeff = 0, .pow = 0, .next = NULL };

    printf("Citanje polinoma iz datoteka...\n");

    // Pozivanje funkcije za čitanje iz datoteka:
    readPolyFromFile(&head1, "polinom1.txt");
    readPolyFromFile(&head2, "polinom2.txt");

    printf("\nPrvi polinom: ");
    printPoly(&head1);

    printf("Drugi polinom: ");
    printPoly(&head2);

    // Zbrajanje
    Position zbir = addPolynomials(&head1, &head2);
    printf("Zbir polinoma: ");
    printPoly(zbir);

    // Množenje
    Position produkt = multiplyPolynomials(&head1, &head2);
    printf("Produkt polinoma: ");
    printPoly(produkt);

    return 0;
}


