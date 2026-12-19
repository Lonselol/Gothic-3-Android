# Testy

## Testy bez gry (`ctest`, `ninja check_combat`)

Programy z `tests/` (walka na zastępczych ciałach, NPC, materiały, zadania…) – nie potrzebują plików gry. Przed commitem
zmian walki: `ninja check_combat` (musi skończyć się „all passed”).

## Testy scenariuszy w grze (Fix 1203)

Sprawdzają rzeczy, które wymagają prawdziwego świata (World, walka portu, skrypty `Script_Game.dll`, zapis), na
telefonie z danymi gry gracza.

### Uruchomienie

- konsola (tryb testowy): `test scenarios` – wszystkie po kolei; `test <nazwa> [postać]` – jeden;
- albo w ustawieniach **Testy i logi → Testy scenariuszy** (stuknięcie „uruchom”).

W trakcie nie dotykać ekranu: otwarcie pauzy, torby albo konsoli przerywa testy (wynik FAIL „przerwany przez gracza”,
kopia gry się wczytuje). Okienka wskazówek i rozmowy, które wejdą w drogę, są zamykane.

### Kopia gry

Przed pierwszym scenariuszem gra zapisuje się do `Gothic3Android/saves/scenario_backup.sav` (zwykły zapis portu).
Po każdym scenariuszu i na końcu ta kopia jest wczytywana – każdy scenariusz zaczyna od tego samego stanu, a gra gracza
zostaje taka, jak przed testem. Scenariusz `quicksave` odkłada szybkie zapisy gracza (`quicksave1..5.sav` i miniatury) do
`saves/scenario_qs/` i przywraca je razem z datami plików (kolejność rotacji się nie zmienia). Kopia `scenario_backup.sav`
zostaje na dysku.

### Wynik

W logu:

```
SCENARIO <nazwa>: begins (1 of 7, Fix …)
SCENARIO <nazwa>: step N - waits for: …
SCENARIO <nazwa>: PASS (co widział) [Fix …, czas s]
SCENARIO <nazwa>: FAIL – <co było, czego oczekiwano, które linie logu obejrzeć> [Fix …, czas s]
SCENARIO <nazwa>: SKIP – <dlaczego nie dało się go tu uruchomić>
SCENARIOS: N passed, M failed, K skipped
```

oraz krótki plik `Gothic3Android/scenarios.txt` (data, rozmiar `Script_Game.dll`, linie wyników, podsumowanie) – ten plik
odsyła użytkownik.

### Czas

Świat biegnie w czasie rzeczywistym: logika klatki (`World::updateNpcs`, walka, skrypty) jest wykonywana w
`Viewer::render` razem z rysowaniem (pozy postaci są liczone do buforów tej klatki), więc szybszej pętli samej logiki
nie ma. Czekania liczą sekundy gry (bez czasu ekranu wczytywania); limit jednego scenariusza 180 s gry / 300 s
rzeczywistych. Przewijanie czasu i nieśmiertelność z konsoli są na czas testów wyłączone. Całość: ok. 3–6 min.

### Scenariusze

Ustawienie sytuacji idzie funkcjami portu jak przyciski gracza – logika, którą test sprawdza, nie jest omijana.
Liczby czekania i odległości są wartościami testu (nie gry).

| nazwa | poprawki | gdzie | co robi | co sprawdza |
|---|---|---|---|---|
| `raid` | 1189, 1191, 1196, 1197, 1198 | początek nowej gry, Ardea (do 90 m od środka) | życie bohatera do 8 %, czeka na cios orka | obrońcy napadu: tylko Hamlar (`militia`/`defender`); niewolnicy `Slave_*` poza walką; cele orków (`npcFightTarget`): bohater, towarzysz albo Hamlar; ogłuszenie (nie śmierć); po ogłuszeniu ork walczy z kimś innym; nieprzytomny 3–12 s (gracz 5 s, `FUN_10007790`); po wstaniu stan walki `idle` i przyciski odblokowane (`heroDownLock`) |
| `calm [postać]` | 808, 1192 | spokojna osoba do 40 m (bez punktu straży), albo podana | bohater 110 cm przed nią, broń wyciągnięta, cios (wciśnięcie ataku) co 1,5 s | pierwszy cios: zadanie `ZS_ReactToDamage`; drugi: walka (wrogi albo cel = bohater); życie bohatera do 10 % – powalenie bez zabicia; wstaje |
| `quicksave` | 1190 | wszędzie | +137 złota, szybki zapis, −50 złota i 4 m w bok, szybkie wczytanie | zapis trafił do wolnego/najstarszego miejsca i jest najnowszy; po wczytaniu złoto i miejsce (< 150 cm) jak w zapisie |
| `rune` | 1188 | wszędzie | runa teleportu z ekwipunku (wyuczona) albo zwój (z ekwipunku lub dany do testu) na pasek (miejsce 0), użycie jak klawiszem paska | teleport > 10 m; przez 3 s: brak runy w ręce, PS_Magic wyłączony, nic wybranego; brak linii `PS_Magic_Reload 0x1007ca40` |
| `campfire` | 1157, 1169, 1174 | ognisko (UseType 88) do 40 m | bohater 150 cm od ogniska, użycie jak przyciskiem akcji – bez surowego mięsa, potem z 2× `It_Meat_Raw` | bez mięsa brak okna smażenia; z mięsem okno otwarte i nadal otwarte po 0,8 s; smażenie (jak stuknięcie w oknie) daje +2 `It_Meat_Fried`, 0 surowego, okno zamyka się samo |
| `perception [postać]` | 646, 1199 | zwierzę `GetAttitudeToPlayer` 3 Angry (albo 4 Hostile) do 60 m | jedno wywołanie `AssessActivePerception` na sucho, bohater 9 m od zwierzęcia, broń schowana | `Script_Game.dll` = 1 265 664 B; `AssessActivePerception` (0x100295f0) dochodzi do końca; w 15 s `ZS_Threaten` albo atak |
| `dual` | 1165, 1175, 1201 | wszędzie | `Perk_1H1H_1` (dany, jeśli brak), dwie bronie 1H (z ekwipunku albo dane), druga do lewej ręki, wyciągnięcie | druga broń w lewej ręce (`dualWield`); walka na ruchach pary; `Attack`, `QuickAttackR`, `QuickAttackL` z plików `_1h_1h_` |

W każdym scenariuszu: bohater nieprzytomny (`ZS_Unconscious`) w stanie walki Idle ponad 1 s to FAIL („słup soli”,
Fix 1198).

### Czego jeszcze nie ma

Pojedynek z Toporkiem, uwolnienie niewolników i Kliffa – potrzebują zapisu w tym miejscu fabuły i przebiegu rozmów
(do dodania z zapisem od użytkownika). Lista w `DoIT.md` (sekcja „Sterowanie, HUD, ekwipunek, ustawienia”).
