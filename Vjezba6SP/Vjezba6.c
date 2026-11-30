#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl {
    char naziv[100];
    int kolicina;
    double cijena;
    struct Artikl* next;
} Artikl;

typedef struct Racun {
    char datum[15];
    Artikl* artikli;
    struct Racun* next;
} Racun;

Artikl* noviArtikl(char* naziv, int kolicina, double cijena) {
    Artikl* novi = (Artikl*)malloc(sizeof(Artikl));
    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->next = NULL;
    return novi;
}

Artikl* ubaciArtiklSortirano(Artikl* head, char* naziv, int kolicina, double cijena) {
    Artikl* novi = noviArtikl(naziv, kolicina, cijena);

    if (head == NULL || strcmp(naziv, head->naziv) < 0) {
        novi->next = head;
        return novi;
    }

    Artikl* trenutni = head;
    while (trenutni->next != NULL && strcmp(trenutni->next->naziv, naziv) < 0) {
        trenutni = trenutni->next;
    }

    novi->next = trenutni->next;
    trenutni->next = novi;
    return head;
}

Racun* noviRacun(char* datum) {
    Racun* novi = (Racun*)malloc(sizeof(Racun));
    strcpy(novi->datum, datum);
    novi->artikli = NULL;
    novi->next = NULL;
    return novi;
}

Racun* ubaciRacunSortirano(Racun* head, Racun* novi) {
    if (head == NULL || strcmp(novi->datum, head->datum) < 0) {
        novi->next = head;
        return novi;
    }

    Racun* trenutni = head;
    while (trenutni->next != NULL && strcmp(trenutni->next->datum, novi->datum) < 0) {
        trenutni = trenutni->next;
    }

    novi->next = trenutni->next;
    trenutni->next = novi;
    return head;
}

int ucitajArtikle(FILE* fr, Racun* r) {
    char red[256];
    while (fgets(red, sizeof(red), fr) != NULL) {
        char nazivArtikla[100];
        int kolicina;
        double cijena;

        if (sscanf(red, " %99[^,], %d, %lf", nazivArtikla, &kolicina, &cijena) == 3) {
            r->artikli = ubaciArtiklSortirano(r->artikli, nazivArtikla, kolicina, cijena);
        }
    }
    return 1;
}

Racun* ucitajPodatke(char* glavnaDatoteka) {
    FILE* f = fopen(glavnaDatoteka, "r");
    if (f == NULL) {
        printf("Ne mogu otvoriti datoteku %s\n", glavnaDatoteka);
        return NULL;
    }

    Racun* listaRacuna = NULL;
    char nazivRacuna[200];

    while (fscanf(f, "%199s", nazivRacuna) == 1) {
        FILE* fr = fopen(nazivRacuna, "r");
        if (fr == NULL) {
            printf("Ne mogu otvoriti racun: %s\n", nazivRacuna);
            continue;
        }

        char datum[20];
        if (fscanf(fr, "%19s", datum) != 1) {
            fclose(fr);
            continue;
        }

        Racun* r = noviRacun(datum);
        ucitajArtikle(fr, r);

        fclose(fr);
        listaRacuna = ubaciRacunSortirano(listaRacuna, r);
    }

    fclose(f);
    return listaRacuna;
}

int ispisiListu(Racun* head) {
    Racun* r = head;
    while (r != NULL) {
        printf("\nDatum: %s\n", r->datum);
        Artikl* a = r->artikli;
        while (a != NULL) {
            printf("  - %s \n kolicina: %d \n cijena: %.2f\n", a->naziv, a->kolicina, a->cijena);
            a = a->next;
        }
        r = r->next;
    }
    return 1;
}

int pretrazi(Racun* head, char* trazeniArtikl, char* odDatum, char* doDatum) {
    int ukupnaKolicina = 0;
    double ukupnoPotroseno = 0.0;

    Racun* r = head;
    while (r != NULL) {
        if (strcmp(r->datum, odDatum) >= 0 && strcmp(r->datum, doDatum) <= 0) {
            Artikl* a = r->artikli;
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

    printf("\n'%s' u razdoblju od %s do %s:\n", trazeniArtikl, odDatum, doDatum);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f\n", ukupnoPotroseno);
    return 1;
}

int oslobodiMemoriju(Racun* head) {
    while (head != NULL) {
        Racun* pnext = head->next;

        Artikl* a = head->artikli;
        while (a != NULL) {
            Artikl* apnext = a->next;
            free(a);
            a = apnext;
        }

        free(head);
        head = pnext;
    }
    return 1;
}

int main() {
    Racun* racuni = ucitajPodatke("racuni.txt");

    ispisiListu(racuni);

    char trazeniArtikl[100];
    char odDatum[20];
    char doDatum[20];

    printf("\nUnesite naziv artikla: ");
    scanf("%99s", trazeniArtikl);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%19s", odDatum);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%19s", doDatum);

    pretrazi(racuni, trazeniArtikl, odDatum, doDatum);

    oslobodiMemoriju(racuni);
    return 0;
}