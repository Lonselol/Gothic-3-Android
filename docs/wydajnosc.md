# Profilowanie na Androidzie

Log jest zapisywany w `Download/Gothic3-log.txt` (Fix 1220). Co około 10 sekund aktywnej gry pojawiają się dwie linie
`profile:`. Okno jest zerowane po wyjściu z ekranu gry; czasy są rzeczywiste, niezależne od przyspieszenia gry i
limitu kroku symulacji. Odstęp ponad 5 s jest liczony, ale oznaczany jako możliwa pauza w tle.

- `frames`, `window_ms`, `fps`: liczba klatek, czas i średni FPS w tym oknie. `frame_ms_p95`, `p99`, `max` to
  odpowiednio 95. i 99. percentyl oraz najdłuższy odstęp między klatkami. Histogram ma rozdzielczość 1 ms i zakres
  do 1000 ms, maksimum nie jest ograniczone. `over33` i `over50` liczą klatki powyżej tych progów w ms.
- `stream_cells`, `stream_update_ms`, `stream_max_ms`: liczba wczytanych komórek, suma czasu wszystkich wywołań
  `World::update` oraz najdłuższe wywołanie w oknie. Obejmuje także przeszukiwanie i zwalnianie komórek; nie jest to
  osobny pomiar GPU. `cells`, `meshes`, `textures`, `drawn`, `player_xz`, ustawienia odległości i cieni pomagają
  porównać obciążenie i miejsca. Liczniki siatek i tekstur obejmują cache, nie rozmiar pamięci.
- `process_rss_kib` i `process_peak_rss_kib` pochodzą z `/proc/self/status` (RSS i VmHWM procesu gry); nie są
  całkowitą pamięcią urządzenia ani pełnym pomiarem pamięci GPU.
- `android_thermal_status` to stan systemu Android: 0 brak ograniczeń, 1 lekkie, 2 umiarkowane, 3 poważne,
  4 krytyczne, 5 awaryjne, 6 wyłączenie. API jest odpytywane dynamicznie; na starszych lub nieobsługujących
  urządzeniach wynik to `unavailable`. `battery_temp_c` jest obecnie oznaczane jako `unavailable`; callback JNI
  temperatury baterii został wyłączony, aby odizolować możliwy problem startu aplikacji.

Przy uruchamianiu `npc_lrentdat` i `location_node` podają liczbę plików, rozpakowanych bajtów i encji oraz sumę
czasu odczytu (`read_us`, razem z dekompresją i oczekiwaniem na archiwum) i parsowania (`parse_us`). Region wynika
z nazwy pliku; wpis `other` obejmuje także dane wspólne. `archive` wskazuje rzeczywiste archiwum wybrane przez VFS,
także gdy nadpisuje je patch. NPC i warstwy lokacji są obecnie czytane podczas inicjalizacji, a nie strumieniowane
osobno podczas przekraczania granicy regionu.

Dla każdej komórki `cell_node` podaje źródło `.node`, archiwum, rozmiar, odczyt, parsowanie i łączny czas budowy
komórki w mikrosekundach. Łączny czas obejmuje tworzenie obiektów i potrzebnych zasobów, nie tylko odczyt
`Projects_compiled.pak`. `npc_build` pojawia się przy budowie postaci trwającej co najmniej 16 ms. Wpisy pozwalają
skorelować moment zacięcia z konkretną pracą, ale same nie dowodzą, że była ona jedyną przyczyną. Pomiar nie
rozróżnia czasu GPU ani oczekiwania na wyświetlacz.

Do porównania przejdź w tych samych ustawieniach kolejno przez Myrtanę, Varant i Nordmar; zbierz też log po dłuższej
sesji. Zapisz miejsce i przybliżony czas zacięcia, a przy ostrzeżeniu telefonu o temperaturze przerwij test.
Zmniejszenie odległości widzenia lub wyłączenie cieni to istniejące opcje do osobnego porównania; nie są zmieniane
automatycznie. Bez pomiarów z telefonu nie można stwierdzić, czy i kiedy występuje throttling ani czy zmiana ustawień ograniczy nagrzewanie.

## Zacięcia i spadki FPS (Fix 486–488)

Wnioski z logu z telefonu (Adreno 840, odległość 600 m, cienie wysokie):

- **Pojedyncze zacięcia 0,46–0,8 s** (`max` w oknie) pokrywały się z `npc_build` pierwszego dzika, wilka, jelenia,
  goblina… (550–794 ms). Przyczyna: ruchy rodzaju (`World::motionsOf`, `World::fightMoves`) szukano przez
  `Vfs::find` dziesiątki razy, a każde wywołanie przechodzi po nazwach wszystkich plików gry. Teraz `Vfs::findPrefix`:
  posortowana lista nazw (budowana raz) i skok `lower_bound` do początku nazwy. Ślad:
  `profile: kind_motions kind=… files=… total_us=…`.
- **Długie odcinki ~40 FPS** w Ardei i okolicy (x 88000–92000, z −9000…−13000; także 70000–76000, −11000…−16000):
  `frame_ms_p95` 36–40 ms i `max` 41 ms w całym oknie – równe klatki, nie zacięcia. Taki rozkład (średnio ~25 ms
  z klatkami 16,7 i 33 ms) wygląda na zaokrąglanie do synchronizacji pionowej: praca klatki trochę ponad 16,7 ms.
  `android_thermal_status` przez cały czas 0, `drawn` nie koreluje. W tych miejscach kolizja wokół bohatera ma
  450–730 tys. trójkątów (gdzie indziej 10–60 tys.) i była budowana od nowa przy każdym podniesionym przedmiocie.
  Teraz tylko wtedy, gdy przedmiot był jej częścią. Czy to procesor, czy GPU, pokaże nowa linia:
  `profile: split_ms gpu_wait= logic= draw= present= limit_sleep= collision_tris=` (średnie na klatkę w oknie:
  czekanie na GPU, SI i walka, nagrywanie rysowania, `submit` + `present`, sen limitu klatek). Przebudowa kolizji
  ma czas w linii `collision: … build_ms=`.
- **Wczytanie komórki** do 144 ms (`cell_node … total_us`) – osobne, krótkie przycięcia przy przekraczaniu granicy.

### Limit klatek

Opcje → Licznik klatek → **Limit klatek**: bez limitu, 30, 45, 60 (`settings.ini`: `fpslimit=0..3`). Przed
`present` program śpi do terminu klatki; terminy idą co okres bez dryfu, a klatka spóźniona o więcej niż okres
zaczyna odliczanie od nowa. Równe 30 albo 45 klatek jest płynniejsze niż skoki 40–60 i mniej grzeje telefon. Wybrany
limit stoi w linii `profile: frames=… fps_limit=` i `fps limit: N` po zmianie. To nasza opcja: gra na PC ma tylko
synchronizację pionową.

Test Fix 488 (limit 45): wyszło stałe 40 FPS. `split_ms`: GPU 6 ms, logika 5–8 ms, rysowanie 5–8 ms, sen limitu 6 ms,
razem 25 ms. Ekran 120 Hz pokazuje klatki co 8,3 ms, więc osiągalne są tylko 120, 60, 40, 30, 24 FPS, a 45
spada do 40. Fix 489 prosi Androida o częstotliwość ekranu równą limitowi
(`ANativeWindow_setFrameRateWithChangeStrategy`, zgodność `FIXED_SOURCE`, zmiana zawsze). Przy 45 system może
przełączyć ekran na 90 Hz, jeśli ten tryb istnieje. Wynik: `fps limit: display asked for 45 Hz …: … 0` (0 =
przyjęte). Czy ekran naprawdę się przełączył, pokaże `fps` w liniach `profile:`.

## Nagrywanie rysowania i percepcja (Fix 968–969, bez pomiaru z telefonu)

- `World::draw`: Tempest przy każdym `setBinding` oznacza zestaw przypięć jako zmieniony i przy następnym `draw`
  przygotowuje nowy zestaw deskryptorów. Port przypinał 3 tekstury przy każdej części każdego obiektu, także te same co
  poprzednio. Teraz przypięcie idzie tylko wtedy, gdy tekstura się zmienia (po zmianie potoku od nowa), widoczne obiekty
  są sortowane według tekstury i siatki, a normalna mapa i tryb części są liczone raz (nieważne po wczytaniu normalnej
  mapy albo przełączeniu reliefu: `World::drawGen`). Cienie: część bez progu alfy nie zmienia tekstury (shadow.frag
  czyta ją tylko do testu alfy). Ślad: `profile: draw_binds set=… skipped=… drawn=…` (ostatnia klatka).
  **[nasze]** części przezroczyste różnych siatek nie są sortowane według odległości – jak wcześniej.
- Percepcja (Fix 969): `HasImportantInfo` / `HasCommentInfo` liczone raz na osobę w rundzie `zonesUpdate` (0,5 s);
  osoba bez rozmów pomijana od razu; po rozmowie i komentarzu liczone od nowa. Ślad: `info_queries=… info_cached=…`.
- Nie zrobione bez logu: wczytywanie komórek w wątku w tle, rzadsza aktualizacja dalekich postaci, kolizja z `.xnvmsh`.

## Dalekie postacie i przycięcia skryptów (Fix 998)

- Postać dalej niż 30 m od bohatera (nie w walce, nie w napadzie ani bitwie o miasto, nie w drużynie, nie pod
  kontrolą) dostaje aktualizację co czwartą klatkę z czasem tych czterech klatek (najwyżej 0,25 s) – rutyna, chód
  i ruch idą tym samym tempem, większymi krokami. W profilu: `far_updates_put_off`.
- Strefy właścicieli spoza plików miast (`ownerZonesOutside`, 269 plików, ok. 600 ms) czytane za ekranem wczytywania.
- `profile: slow part …` podaje teraz liczbę instrukcji x86 i trzy funkcje silnika portu, które zajęły najwięcej
  czasu w tej części – żeby następną poprawkę zrobić w tym miejscu, które naprawdę kosztuje.

## Przebiegi rysowania (Fix 999)

- Cienie wyłączone: mapa cieni czyszczona raz, potem zostawiana (była czyszczona co klatkę – w profilu
  `shadow_maps drawn=3165 kept=0` przy `shadows_setting=0`).
- Woda ma osobny przebieg (czyta głębię świata), a na kafelkowym GPU telefonu każdy osobny przebieg zapisuje i wczytuje
  cały obraz. Gdy w kadrze nie ma wody, przebieg jest pomijany (`water_passes_left_out` w profilu).

## Promienie przez kolizję (Fix 1000)

- `World::raycast` przechodzi tylko przez kubełki siatki kolizji leżące na drodze promienia (od najbliższego, koniec,
  gdy trafienie jest bliżej niż następny kubełek), każdy trójkąt sprawdzany raz. Wcześniej – wszystkie kubełki
  prostokąta obejmującego promień, te same trójkąty wielokrotnie. Sprawdzone na 20 000 losowych promieni wobec starej
  wersji: te same trafienia (poza promieniami wychodzącymi spoza siatki – dla nich zostaje stary sposób).
- Walczący patrzy na przeciwnika (IsFreeLOS / IsFreeLOSKneeHeight) i sprawdza drogi uniku (CanEvade, 3 promienie)
  co 0,15–0,25 s zamiast w każdej klatce [nasze]. W logu z Reddock walka zajmowała 5–11 ms na klatkę.
