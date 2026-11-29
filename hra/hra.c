/* Jednoducha hra v style Pac-Mana */
#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIRKA 15
#define VYSKA 9
#define POCET 5       /* pocet nepriatelov */
#define MAX_LEVEL 5
#define XP_NA_LEVEL 30
#define LIECENIE 10
#define SUBOR "save.dat"

/* obrazky (emoji); poradie duchov: Blinky, Pinky, Inky, Clyde, Sue */
#define IKONA_HRAC "😀"
const char *IKONY[POCET] = {"👻", "👽", "🤖", "👾", "👹"};

typedef struct {
    char meno[10];
    int x, y;
    int hp, utok, obrana, xp;
} Nepriatel;

typedef struct {
    char mapa[VYSKA][SIRKA + 1];
    int x, y;
    int hp, maxHp, utok, obrana, level, xp;
    Nepriatel nepriatelia[POCET];
    char sprava[80];
} Hra;

/* ========== PRVOK: MAPA ========== */

const char *MAPA[VYSKA] = {
    "###############",
    "#.....#.......#",
    "#.###.#.###.#.#",
    "#.#.........#.#",
    "#.#.##.#.##.#.#",
    "#......#......#",
    "#.###.....###.#",
    "#.....#.#.....#",
    "###############",
};

void novaHra(Hra *h)
{
    /*            meno      x   y  HP utok obrana XP */
    Nepriatel zoznam[POCET] = {
        {"Blinky", 13, 1, 20,  7, 1, 20},
        {"Pinky",  13, 7, 25,  8, 2, 25},
        {"Inky",    1, 7, 30,  9, 3, 30},
        {"Clyde",   7, 3, 35, 11, 4, 35},
        {"Sue",     9, 6, 50, 13, 5, 50},
    };

    memset(h, 0, sizeof *h);
    for (int y = 0; y < VYSKA; y++)
        strcpy(h->mapa[y], MAPA[y]);
    for (int i = 0; i < POCET; i++)
        h->nepriatelia[i] = zoznam[i];

    h->x = 1;
    h->y = 1;
    h->mapa[1][1] = ' ';
    h->hp = h->maxHp = 50;
    h->utok = 10;
    h->obrana = 2;
    h->level = 1;
    strcpy(h->sprava, "Poraz vsetkych 5 duchov!");
}

/* ========== PRVOK: LEVELY ========== */

void pridajXP(Hra *h, int body)
{
    h->xp += body;
    while (h->level < MAX_LEVEL && h->xp >= XP_NA_LEVEL) {
        h->xp -= XP_NA_LEVEL;
        h->level++;
        h->maxHp += 10;
        h->utok += 3;
        h->obrana += 1;
        sprintf(h->sprava, "Novy level %d!", h->level);
    }
}

/* ========== PRVOK: SAVE / LOAD ========== */

int ulozHru(const Hra *h)
{
    FILE *f = fopen(SUBOR, "wb");
    if (f == NULL)
        return 0;
    int ok = fwrite(h, sizeof *h, 1, f) == 1;
    if (fclose(f) != 0)
        ok = 0;
    return ok;
}

int nacitajHru(Hra *h)
{
    Hra nova;
    FILE *f = fopen(SUBOR, "rb");
    if (f == NULL)
        return 0;
    int ok = fread(&nova, sizeof nova, 1, f) == 1;
    fclose(f);
    if (ok)
        *h = nova; /* prepiseme iba po uspesnom nacitani */
    return ok;
}

/* ========== PRVOK: QUALITY OF LIFE (farebne rozhranie) ========== */

void kresli(const Hra *h)
{
    erase();
    for (int y = 0; y < VYSKA; y++) {
        for (int x = 0; x < SIRKA; x++) {
            char c = h->mapa[y][x];
            int farba = (c == '#') ? 1 : 0;
            attron(COLOR_PAIR(farba));
            mvaddch(y, x * 2, c);
            addch(c == '#' ? '#' : ' '); /* druhy znak policka */
            attroff(COLOR_PAIR(farba));
        }
    }
    for (int i = 0; i < POCET; i++) {
        const Nepriatel *n = &h->nepriatelia[i];
        if (n->hp > 0) {
            mvaddstr(n->y, n->x * 2, IKONY[i]);
        }
    }
    mvaddstr(h->y, h->x * 2, IKONA_HRAC);

    mvprintw(10, 0, "Level %d  XP %d  HP %d/%d  Utok %d  Obrana %d",
             h->level, h->xp, h->hp, h->maxHp, h->utok, h->obrana);
    mvprintw(11, 0, "%s", h->sprava);
    mvprintw(13, 0, "WASD pohyb | U uloz | L nacitaj | Q koniec");
    for (int i = 0; i < POCET; i++) /* legenda */
        mvprintw(14, i * 11, "%s %s", IKONY[i], h->nepriatelia[i].meno);
    refresh();
}

/* ========== PRVOK: BOJ ========== */

int zranenie(int utok, int obrana)
{
    int z = utok - obrana + rand() % 4; /* nahoda 0 az 3 */
    return z < 1 ? 1 : z;
}

/* Tahovy suboj; skonci, ked niekto nema HP */
void boj(Hra *h, Nepriatel *n)
{
    char sprava[80] = "Duch ta chytil!";

    while (h->hp > 0 && n->hp > 0) {
        erase();
        mvprintw(0, 0, "SUBOJ: %s", n->meno);
        mvprintw(2, 0, "Ty:   HP %d  utok %d  obrana %d",
                 h->hp, h->utok, h->obrana);
        mvprintw(3, 0, "Duch: HP %d  utok %d  obrana %d",
                 n->hp, n->utok, n->obrana);
        mvprintw(5, 0, "%s", sprava);
        mvprintw(7, 0, "1 Utok   2 Liecenie (+%d HP)", LIECENIE);
        refresh();

        int k = getch();
        if (k == '1') {
            int z = zranenie(h->utok, n->obrana);
            n->hp -= z;
            sprintf(sprava, "Dal si %d zranenia.", z);
        } else if (k == '2') {
            h->hp += LIECENIE;
            if (h->hp > h->maxHp)
                h->hp = h->maxHp;
            strcpy(sprava, "Vyliecil si sa.");
        } else {
            continue; /* iny klaves nic nerobi */
        }

        if (n->hp > 0) {
            int z = zranenie(n->utok, h->obrana);
            h->hp -= z;
            sprintf(sprava + strlen(sprava), " Duch ti dal %d.", z);
        }
    }

    if (h->hp > 0) {
        sprintf(h->sprava, "Porazil si: %s", n->meno);
        pridajXP(h, n->xp);
    }
}

void skontrolujBoj(Hra *h)
{
    for (int i = 0; i < POCET; i++) {
        Nepriatel *n = &h->nepriatelia[i];
        if (h->hp > 0 && n->hp > 0 && n->x == h->x && n->y == h->y)
            boj(h, n);
    }
}

/* ========== POHYB ========== */

void pohniHraca(Hra *h, int dx, int dy)
{
    int x = h->x + dx, y = h->y + dy;
    if (h->mapa[y][x] == '#')
        return;
    h->x = x;
    h->y = y;
    if (h->mapa[y][x] == '.') { /* bodka: +1 XP a +1 HP */
        h->mapa[y][x] = ' ';
        if (h->hp < h->maxHp)
            h->hp++;
        pridajXP(h, 1);
    }
}

/* Kazdy duch sa s 50 % sancou pohne nahodnym smerom */
void pohniDuchov(Hra *h)
{
    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};

    for (int i = 0; i < POCET; i++) {
        Nepriatel *n = &h->nepriatelia[i];
        int s = rand() % 4;
        if (n->hp > 0 && rand() % 2 == 0 &&
            h->mapa[n->y + dy[s]][n->x + dx[s]] != '#') {
            n->x += dx[s];
            n->y += dy[s];
        }
    }
}

int zivychDuchov(const Hra *h)
{
    int pocet = 0;
    for (int i = 0; i < POCET; i++)
        if (h->nepriatelia[i].hp > 0)
            pocet++;
    return pocet;
}

int main(void)
{
    Hra h;
    int k = 0;

    srand(time(NULL));
    novaHra(&h);

    /* PRVOK QUALITY OF LIFE: ovladanie bez Enteru */
    setlocale(LC_ALL, ""); /* aby fungovali emoji */
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    start_color();
    init_pair(1, COLOR_BLUE, COLOR_BLUE);    /* stena */

    while (k != 'q') {
        int dx = 0, dy = 0;

        /* koniec hry: R spusti novu hru, Q ukonci program */
        if (h.hp <= 0 || zivychDuchov(&h) == 0) {
            erase();
            mvprintw(1, 2, h.hp > 0 ? "VYHRAL SI!" : "PREHRAL SI!");
            mvprintw(3, 2, "R nova hra | Q koniec");
            refresh();
            k = getch();
            if (k == 'r')
                novaHra(&h);
            continue;
        }

        kresli(&h);
        k = getch();

        if (k == 'w' || k == KEY_UP) dy = -1;
        if (k == 's' || k == KEY_DOWN) dy = 1;
        if (k == 'a' || k == KEY_LEFT) dx = -1;
        if (k == 'd' || k == KEY_RIGHT) dx = 1;
        if (k == 'u')
            strcpy(h.sprava, ulozHru(&h) ? "Ulozene." : "Chyba ukladania.");
        if (k == 'l')
            strcpy(h.sprava, nacitajHru(&h) ? "Nacitane." : "Chyba nacitania.");

        if (dx != 0 || dy != 0) {
            pohniHraca(&h, dx, dy);
            skontrolujBoj(&h);
            pohniDuchov(&h);
            skontrolujBoj(&h);
        }
    }

    endwin();
    return 0;
}