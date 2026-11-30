# Duchovia v bludisku

Jednoduchá terminálová hra v C (ncurses). Si `smajlik`, poraz 5 duchov. Ak ti HP klesne na 0, prehral si.

## Spustenie

```bash
cd ~/Ccko/hra
make run
```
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
## Prvky (všetko v `hra.c`)

| Prvok | Funkcie |
|---|---|
| Mapa 15×9 | `MAPA`, `novaHra`, `pohniHraca` |
| Levely | `pridajXP` |
| Save/Load | `ulozHru`, `nacitajHru` |
| Quality of Life | `kresli`, nastavenie ncurses v `main` |
| Boj | `boj`, `zranenie`, `skontrolujBoj` |
