# Duchovia v bludisku

Jednoduchá terminálová hra v C (ncurses). Si `@`, poraz 5 duchov. Ak ti HP klesne na 0, prehral si.

## Spustenie

```bash
make run
```

Bez `make`: `clang hra.c -o hra -lncurses && ./hra`
(Na Linuxe treba `libncurses-dev`.)

## Ovládanie

| Kláves | Akcia |
|---|---|
| WASD / šípky | pohyb |
| U | uložiť |
| L | načítať |
| Q | koniec (neuloží) |
| 1 / 2 | v súboji útok / liečenie (+10 HP) |

- Duchovia sa pohnú po každom tvojom kroku (50 % šanca).
- Bodka dáva +1 XP a +1 HP.
- 30 XP = nový level (max. 5): +10 HP, +3 útok, +1 obrana, plné vyliečenie.
- Zranenie = útok − obrana + náhoda 0–3, minimálne 1.
- **Tip:** začni slabšími: Blinky (B), Pinky (P), Inky (I), Clyde (C), Sue (S) nakoniec.

## Prvky (všetko v `hra.c`)

| Prvok | Funkcie |
|---|---|
| Mapa 15×9 | `MAPA`, `novaHra`, `pohniHraca` |
| Levely | `pridajXP` |
| Save/Load | `ulozHru`, `nacitajHru` |
| Quality of Life | `kresli`, nastavenie ncurses v `main` |
| Boj | `boj`, `zranenie`, `skontrolujBoj` |

## Otázky na obhajobe

| Zmena | Kde |
|---|---|
| Silnejší duch, iná pozícia | `zoznam` v `novaHra` |
| Viac levelov / pomalší postup | `MAX_LEVEL`, `XP_NA_LEVEL` |
| Silnejšie liečenie | `LIECENIE` |
| Iná mapa | `MAPA`, pri zmene rozmeru aj `SIRKA`, `VYSKA`; okraj musí byť zo stien |
| Nová akcia v boji | nová vetva `else if` v `boj` a text menu |
| Rýchlejší duchovia | `rand() % 2 == 0` v `pohniDuchov` |

- **Ako funguje ukladanie?** Celá štruktúra `Hra` sa zapíše cez `fwrite` do binárneho súboru `save.dat` a prečíta cez `fread`. Po zmene štruktúry staré uloženie zmaž.
- **Prečo `nova` v `nacitajHru`?** Aby sa rozohraná hra nepokazila, keď čítanie zlyhá.
- **Čo robia `cbreak` a `noecho`?** Kláves príde hneď bez Enteru a nevypíše sa.
