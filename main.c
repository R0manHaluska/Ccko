#include <stdio.h>
#include <string.h>

typedef struct {
    char meno[50];
    char priezvisko[50];
    int hp;
    int mana;
    char povolanie[50];
} Postava;

int uloz(const char *subor, const Postava *p) {
    FILE *f = fopen(subor, "w");
    if (!f) return 0;
    fprintf(f, "%s\n%s\n%d\n%d\n%s\n",
            p->meno, p->priezvisko, p->hp, p->mana, p->povolanie);
    fclose(f);
    return 1;
}

int nacitaj(const char *subor, Postava *p) {
    FILE *f = fopen(subor, "r");
    if (!f) return 0;
    int ok = fscanf(f, " %49[^\n] %49[^\n] %d %d %49[^\n]",
                    p->meno, p->priezvisko, &p->hp, &p->mana, p->povolanie) == 5;
    fclose(f);
    return ok;
}

int main(void) {
    Postava p;

    printf("Meno: ");
    scanf(" %49[^\n]", p.meno);
    printf("Priezvisko: ");
    scanf(" %49[^\n]", p.priezvisko);
    printf("HP: ");
    scanf("%d", &p.hp);
    printf("Mana: ");
    scanf("%d", &p.mana);
    printf("Povolanie: ");
    scanf(" %49[^\n]", p.povolanie);

    if (uloz("postava.txt", &p))
        printf("Ulozene do postava.txt\n");
    else
        printf("Chyba pri ukladani\n");

    Postava n; 
    if (nacitaj("postava.txt", &n))
        printf("Nacitane: %s %s | HP: %d | Mana: %d | %s\n",
               n.meno, n.priezvisko, n.hp, n.mana, n.povolanie);

    return 0;
}