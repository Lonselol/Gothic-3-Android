# Do zrobienia (DoIT)

Lista rzeczy, których port jeszcze nie robi albo robi po swojemu (zgadywane wartości, nasze dodatki). Dopisujemy tu
wszystko, co wyłapiemy w trakcie pracy. Przed poprawianiem danego systemu zajrzyj tutaj. Po zrobieniu punkt usuń
(albo przenieś do `CHANGELOG.md` jako poprawkę).

Oznaczenia: **[brak]** – nie ma tego w porcie; **[zgad]** – jest, ale wartości lub zachowanie zgadywane (nie z DLL ani
`.pak`); **[nasze]** – dodatek portu, którego oryginał nie ma (do sprawdzenia, czy usunąć); **[dane]** – czekamy na
plik lub log od użytkownika.

## Przegląd: aktualność audytu skryptów (do Fix 896)

To jest przegląd źródeł repozytorium, a nie świeża dekompilacja DLL. W repozytorium nie ma folderu `Data`, a we
wskazanym katalogu pobranych plików nie znaleziono `Script_Game.dll` ani `Game.dll`; nie ma więc materiału do
ponownego potwierdzenia pseudokodu, importów ani wartości z gry. Nie należy traktować dawnych liczników ani
historycznych promptów 01–14 jako aktualnego spisu braków.

Kontrola nazw w aktualnym `src/gamescript_index.inc`: 895 wpisów, 893 różne nazwy i 848 różnych adresów. W plikach
`src/*.cpp`, `src/*.h` i `src/*.inc` (bez samego indeksu) znaleziono dokładne wystąpienia 689 wpisów; 206 wpisów nie
ma tam dokładnego wystąpienia nazwy. To tylko statystyka tekstowa: obecność nazwy nie dowodzi kompletnej implementacji,
a jej brak nie dowodzi braku zachowania (część skryptów jest obsługiwana ogólnie albo przez interpreter).
W `src/gamedll.cpp` jest 309 wywołań `M.bind`; nie jest to liczba unikalnych ani wszystkich importów DLL. Dawne wartości
226 podpiętych i 142 brakujących importów wymagają ponownego uruchomienia kontroli na DLL i nie są tu potwierdzone.

Sprawdzone w kodzie i changelogu poprawki względem starszych list:
- podstawowy wybór `FAI_Misted` rzucającego czary/łucznika (Cast/Shoot do dystansu z konfiguracji walki) już istnieje;
- podstawowe strzelanie NPC (`FAI_Ranged`, `npcShoot`, `ZS_Attack_Shoot`) już istnieje; nie oznacza to kompletnej
  obsługi przeładowania, amunicji, animacji ani balansu;
- parada magii kosturem bohatera i maga NPC jest obsługiwana (Fix 892 i 895);
- ochrona bohatera przed ogniem, lodem i błyskawicami jest uwzględniana (Fix 894);
- NPC używa mikstur leczenia podczas walki (Fix 887).

Poniższe sekcje zachowują ustalenia historyczne i wymagają sprawdzenia przed użyciem: przed poprawką porównać wpis z
aktualnym kodem, `DoIT.md` i dostępnymi źródłami gry. Nie implementować pozycji, która jest już zrobiona, ani zgadywać stałych.

- **[częściowo] Magia – dalsze części (Fix 691–699 dały rzucanie z paska, pociski, `MagicInstant`, przywołania i czary obszarowe;
  Fix 744–757 `CanCast` (z `Spl_AnimalForm` i `Spl_DuskToDawn`), PowerCast przez przytrzymanie, `PS_Magic_Reload`, `FlameSword`, mgłę, światło,
  bańkę czasu (także dla bohatera), sen i ogłuszenie z potknięciem, pogodę `Wth_Hailstorm`, stan `PS_Magic` / `_Jump` / `_Sneak`,
  `PS_Magic_Summon_Abort`, rzucanie z księgi zaklęć; Fix 892 dodał brakujące cele bohatera czarów obszarowych i warunek
  parady kosturem NPC, a Fix 895 rozszerzył parę bohatera na `UseType` 0xc/0xf).** Zrobione w Fix 954–955: przywoływanie stworzeń przez NPC (powód ataku `Enemy` zgadywany), ochrony żywiołowe NPC (wszystkie sześć rodzajów, ±10 poziomu wg trudności), podpalenie/zamrożenie bohatera czarami NPC i `MagicBurn`/`MagicFreeze` (z `Perk_ResistHeat`/`Perk_ResistCold`), `ZS_Misted` (obrót ku rzucającemu). **Brak:** `_AI_StandUp` w `ZS_Misted` (port nie ma pozy siedzącej NPC tu), wybór sojusznika dla `MagicHealOther` przez NPC – **w DLL go nie ma** (jedyne użycie `Spl_HealOther` w SI to warunek celu bohatera 0x100aa4a0, reszta to zestawy debugowe); `ZS_Freeze` bohatera tylko wstrzymuje ruch i animację (zgadywane: efekt `eff_magic_icespell_target_01`, rozmrożenie bez efektu rozbicia); obrażenia palenia bohatera 5/s jak u NPC (zgadywane). Przemiany i wędrówka duszy: Fix 724–743, czary NPC: Fix 776, 781.
  **[zgad]**: bez `ShootVelocity` 2000 cm/s (sama jednostka z `Game.dll`, Fix 1102); `FindSpawnPose` (miejsce przywołania: 2 m od bohatera, kilku w kole);
  stan `ZS_*` encji czaru szukany wśród napisów jej szablonu; ciało przywołańca z postaci świata o tej nazwie albo
  `G3_<Słowo>_Body_01`; promień mgły (1000 cm, gdy DLL nie podaje `DAT_10107680`); tor światła (50 cm, 220 cm nad bohaterem);
  bańka czasu: działa na postacie (nie na bohatera), skala liniowo od `MinDistance` do `MaxDistance`, w walce i w planie
  dnia, nie w ruchach z innych systemów; „może odebrać percepcję” w `AssessMist` = żywa postać bez snu; przytrzymanie
  PowerCast tylko palcem na slocie paska (nie z inwentarza ani klawiszem).
- **[brak] Efekty czarów (Fix 704–713, `docs/walka.md`):** skrypty `MagicPoison`, `MagicDisease`, `MagicFear`, `MagicCharm`,
  `MagicBloodlust`, `MagicWordOfControl`, `MagicTameAnimal`, `MagicHealOther`, `MagicOpenLocks`, `MagicRefresh`, `MagicDispel`,
  `MagicCallAnimals`, `MagicHypnosis`, `MagicTelekinesis` (przedmiot) i `MagicSpeedUp` / `MagicKeepStamina` biegną w
  interpreterze (sprawdzone na oryginalnym `Script_Game.dll` w `x86check`) – w grze nie sprawdzone. Telekineza na
  mechanizm: od Fix 1149 drzwi w ognisku (`PSMover::Toggle`); innych `gCMover_PS` (dźwignie, kraty) port nie czyta; telekineza celuje tylko w przedmiot w ognisku (do
  2,3 m), nie w dowolny przedmiot w polu widzenia; `MagicHypnosis`, `MagicSummonArmyOfCuteness`, `MagicSpeedUp`,
  `MagicKeepStamina` nie mają szablonu czaru w grze (woła je inny skrypt lub przedmiot) – port wywoła je tylko natywnie
  (króliki) albo gdy któryś przedmiot ich zażąda.
  **[zgad]**: jednostka prędkości `PSRigidBody::HoverTo` (przyjęte cm/s); koszt sprintu liczony jako ciągły na sekundę,
  a gra odejmuje go raz na sekundę (`OnTick`); `PartyMemberType` 1 dla członka drużyny bez zapisu ze skryptów fabuły;
  `CanGoto` (Fix 1140) jak `gCNavigationMap` tylko tam, gdzie port zna strefę punktu – gdzie indziej własne `findPath`.
- **[zgad]** `Entity::FindSpawnPose` (Fix 724, 730, 736): pętla, tabela dziewięciu kandydatów, trzy przebiegi (podniesienie
  1, 101, 201 cm), stałe 150 / ×1,5 / 100 odczytane z oryginalnego `Script.dll`. Nadal zgadywane: który z dwóch poziomych
  kierunków macierzy jest „przed”, a który „w bok” (przyjęte: A przed, B w prawo), podniesienie 1 / +100 (wartości z wydania
  CP), promień ciała z `personRadius` portu zamiast pudełka encji, test „wolnego miejsca” (podłoga + czysta linia + brak
  osoby, nie `HasEntityFreePlace` fizyki).
- **[zgad]** Przemiana (Fix 725–726, 731, 736): `DAT_101074f0` = 60 s (oryginał: odczytane); czas liczony co klatkę
  (gra: co sekundę, 0x100b0a10); Confirm = przycisk akcji bez fokusu. Walka zwierzęcia (Fix 730): osobny bojownik z ruchami
  i bronią zwierzęcia, życie w proporcji `StartTransform` / `EndTransform` (Fix 736: obrażenia liczone od maksimum zwierzęcia;
  gdy szablon nie podaje maksimum, bierzemy je z poziomu jak dla każdego stwora), poziom bohatera, doświadczenie z zabójstw
  trafia do bohatera. Ochrona początkującego wyłączona przez `IsTransformed` (Fix 736, `CanBeKilled` 0x1002da00, wiązanie
  `PSNpc::IsTransformed`). Gatunek 0x17 (`SetTreatWaterAsSolid`, Fix 736): powierzchnia wody jest podłogą, bohater nie pływa –
  **[zgad]** odczyt flagi; gałąź `TransformBack` z tą flagą w dekompilacji jest przesłonięta (zerowana przed użyciem), nie
  przeniesiona. Kamera przy dużych gatunkach (Fix 742): gra nie ma osobnej reguły – skrypty (`Script_Game.dll`) wołają tylko `PSCamera::SetMode`, a tryby mają stałe parametry z `Camera_PC_Camera.tple`; rozmiar ciała wpływa tylko na pozycję głowy w kamerze pierwszej osoby (`GetHeadMat`), której port nie ma. `SendPerceptionTransform` (Fix 736): bohater i zwierzę są jednym ciałem,
  cele wrogów nie wymagają przepięcia (liczone w logu).
  Oswajanie: `World::canTameAnimal` (`CanTameAnimal` 0x1005e800) sprawdza gatunek dla `MagicTameAnimal`
  (czar: Fix 705).
- **Wędrówka duszy (Fix 727, 732, 736):** czas −1 (do Confirm), przezroczystość 0,2 i `SetTimeScale` 0,55 – wartości z
  oryginalnego `Script_Game.dll` (0x10107550/54/58). Duch półprzezroczysty (rastrowanie), animacja 0,55×, nie jest
  odpychany przez ludzi (grupa 0x10). Ciało (status 0x200) jest celem dla wrogów, cios w nie = `ReturnToBody`
  (0x100b4f50). `PS_Ghost_Jump` jako stan: skok ducha to ten sam wzlot co zwykły (log). Kamera tryb 2 (Fix 742): z
  `Camera_PC_Camera.tple`, tryb `CamModeRanged` – odległość 300, punkt celu +50…120, FOV 60…65 (wartości pliku); **[zgad]** FOV jako kąt pionowy, odległość bezwzględna.
- **Świt do zmierzchu (Fix 728, 733):** współczynnik zegara 3840 / 12 = 320 (oryginał potwierdzony), `timer.fTimeScale=0,3`
  mnoży czas klatki. `SetMovementConstraints(_DAT_101074cc)` zapisuje 360, nie zatrzymuje – stanie bohatera (`heroBusy`) jest
  naszym dodatkiem. Kamera tryb 2 jak u ducha (Fix 742).
- **[brak] Przywołańcy:** zapis niesie pozycję, szablon, życie (Fix 736) i listę przedmiotów `e.inventory` (Fix 743; port nie daje przywołańcom własnych przedmiotów, broń bierze z zestawów skarbu szablonu przy walce, więc lista jest dziś pusta). Odwołanie (Fix 734,
  0x10054770): `ZS_RagDollDead` (upadek), poza zasięgiem `AIMode 9`, sterowani (typ 4, pole `Npc::controlled` – ustawia
  `MagicWordOfControl` / `MagicTameAnimal`, Fix 705) – `GO_ControlDismiss`. Stany `ZS_Summoned` (37 funkcji) dotyczą encji czarów
  obszarowych (Fix 699); przywołańcy-ludzie używają zwykłych stanów drużyny.
- **[częściowo] Walka NPC (`ZS_Attack`, Fix 764–783).** Przeniesione: maszyna stanów ruchu (`Goto`, `Sprint`, `GoBack`,
  `StrafeLeft/Right`, `TurnLeft/Right`, `Wait`, `WaitForFlee`, `WaitOnShore`, `WaitForDialog`, `ChangePosition`), wywołania
  zwrotne `OnAttack_*`, `GetCombatWalkMode`, porzucenie pościgu, parada, `CanHit`, gałąź zwierząt (51 / 70 / 40), tryb +0x48,
  `ZS_Attack_DrinkPotion` (warunki klasy, życia, zasięgu, trybu walki i broni celu; stan picia, animacja, zużycie mikstury
  i `ModAttrib` HP), wstawanie z ciosem / paradą (cios z `getUpBlow`), łucznicy (`FAI_Ranged`,
  `ZS_Attack_Shoot`, `_AI_Shoot`, liczenie strzał: `AssureItems` 10–19 przy każdym wejściu, jedna strzała na strzał, `_AI_Reload`
  = `_AI_HoldItems`), magowie (`FAI_Magic`, `ZS_Attack_Cast`, `_AI_Cast`: pociski, `MagicInstant` przez interpreter skryptów,
  `MagicSummon` stanów obszarowych fali / deszczu / mgły; wybór mocy `FUN_10052a10`; mana NPC = 1000 bez ubytku),
  `FAI_Misted` (status 0x40 ustawia mgła `ZS_Mist` w `magic.cpp`), klasyczna gałąź `FAI_Active` (`FUN_1004e940`,
  `FUN_10007030`, `FUN_10006e60`, `FUN_100071b0`), łuk NPC trzymany w `Slot_LeftHand_Weapon`. Wybór ruchów `PierceAttack` /
  `HackAttack` / `SimpleWhirl` / `WhirlAttack` / `FinishingAttack` jest (silnik: Fix 794–798;
  rodzaj wybiera cios tylko z własnym ruchem, `HackAttack` na ruchu `PowerAttack` – zgadywane). **Brak:** `ZS_Evade*` (w archiwach nie ma ruchów `Hero_Evade*`), przywoływanie stworzeń przez
  NPC zrobione w Fix 954 (powód ataku `Enemy` zgadywany), nakładki animacji łuku NPC jako górna część ciała (grane jako cały ruch), strzała
  na cięciwie NPC, uniki celu przed strzałą, stan animacji 15 (`FAI_Active` 0x1004ee00), `ZS_Attack_Cast` czeka na zatrzymanie
  celu. **Zgadywane:** test `CanEvade` (promień 100 cm zamiast siatki nawigacji), tempo wywołań (0,1 s), prędkość kroków wstecz
  i na boki bez ruchu w nazwie (150), lot strzały NPC (jak bohatera; HitMultiplier od Fix 964 z szablonu strzały, `_AI_Shoot` go nie ustawia, a bez wartości w szablonie 1 – zgadywane), mnożnik sprintu 1,4 gdy
  szablon nie podaje, początek zegara gry, 10 s przerwy po porzuceniu celu, cios wstawania (`getUpBlow`: zwykły `Attack`
  na początku drugiego ruchu wstawania, jeśli cel w zasięgu i łuku; test silnika `_AI_GetUpAttack` w `Game.dll` nieczytany),
  promień i czas mgły dla NPC (1000 cm, 20 s bez bonusu `FUN_100580c0`), cel czaru obszarowego NPC (pozycja celu), czy łuk
  NPC ma te same przesunięcia chwytu co bohatera.
  **Do sprawdzenia w grze:** zwierzęta po pierwszym ciosie zawsze szarżują (`SprintAttack` → `PowerAttack`) – dosłownie z `FAI_Active`.
- **[brak] Reakcje NPC (reszta):** `SendPerceptionCmdAttack` / `CmdFollow` / `EnterZone`: żaden DLL ich nie woła po
  nazwie (tylko rejestracja) – nie wiadomo, kiedy silnik je wysyła.
- **[zgad] Reakcje NPC (Fix 805–811):** `HasSVMBlock("Watchfight")` według próbek `SVM_<głos>_Cheer*` (bloki SVM nieczytane);
  punkt widza na arenie – najbliższy wolny `Spectator` w 3000 cm; `ZS_GotoPlayerZone` dochodzi na 300 cm; `CanEvade(2)` w
  `ZS_WatchFight_Loop` przyjęte jako prawda; tempo nakładki oklasków (0,9–1,1) nieużyte; oklaski dla zwycięzcy-NPC, potem
  rutyna; akcje parady 20 / 21 według siły ciosu (24 odczytane).
- **[brak] Rutyny z DLL (reszta po Fix 820–827):**
  - `ZS_Guard_Loop`: broń z szablonu `FUN_1000b120`, akcja 122;
  - percepcja wobec innych postaci (ofiara, wróg, ucieczka) poza czarami – walka portu wiąże wrogość z bohaterem
    (`docs/walka.md`, „Rutyny, drużyny NPC, komentarze”).
- **[zgad] Fix 957–961:** lista informacji osoby bez informacji
  PC_Hero; `ZS_Lee_Teleport` bez ruchu rzucania i przedmiotu w ręce (tylko teleport gracza); `ZS_FollowNPC` biegnie
  ponad 600 cm (argumenty `_AI_Goto_Ext` nieodczytane); `ZS_TravelToDestination` liczy cel jak rutyna dnia.
- **[zgad] Rutyny dnia (Fix 820–827, `src/routine.cpp`):**
  - punkty interakcji `gCInteraction_PS.AnchorPoint` są czytane i przy kotwicy wybierane z jej grupy;
    bez kotwicy nadal przybliżamy strefę promieniem 1000 cm (w DLL nieznalezione; strefę punktu daje teraz
    `navGetZone`, Fix 1139, jeszcze tu nieużyte); `HaveABreak` omija przerwę przy kotwicy;
  - gesty rozmowy to przybliżenie: zwykle `Say_Ambient`, czasem gest przypisany nazwie NPC; ruchu dla konkretnej
    kwestii nie da się ustalić z danych dostępnych w porcie, a gesty gniewu, smutku i błagania nie są dobierane;
  - punkty: pas wysokości ± 300 cm (nasze, w DLL nieznalezione); „bohater na punkcie” = suma kół DCC (Fix 1144),
    od którego punktu liczona odległość – zgadywane;
  - Fix 1141: punkt nieosiągnięty = `GotoStatus` 11, stan kończy się bez czynności; próg `DAT_10308028` nieodczytany
    (port: 150 cm); statusu 15 (`ZS_Deadlock`, 3 s szukania `FindWay`) planer portu nie daje;
  - `SendPerceptionPreach`: zasięg 2000 cm; strażnik bramy = NPC z punktem straży;
  - głaz orków: faza = długość ruchu albo 3 s;
  - `_AI_EnjoyItems`: bez ruchu używania (tylko przedmiot w ręce);
  - `HasSVMBlock("Speech")`: według próbek `svm_<głos>_speech*`;
  - `OnSleep`: „strefa SI typu 1” = dom prywatny bohatera;
  - akcja 122 Ambient = stanie;
  - pliki ruchów według słowa akcji (pętla `hero_*`; u orków ruchy ich rodzaju, mogą brakować).
- **[częściowo] Stworzenia – punkty (Fix 949):** punkty rutyn stworzeń są szukane raz za ekranem ładowania
  (`readCreaturePlaces`); z co najmniej dwoma punktami działają `ZS_AnimalSleep` (+ `OnAnimalSleep`) i `ZS_Monster` /
  `ZS_Monster_Roam`. Ile stworzeń ma punkty i jakich typów – nieznane, dopóki log nie pokaże linii `creature places: …`.
  `ZS_Herd` i `ZS_Goblin_*` są w DLL, ale nic ich nie woła (gobliny idą gałęzią zwierząt `SelectRoutineTask`, punkty
  89–91 dają `ZS_Ambient`) – port też ich nie woła. Tak samo bez pracy (sprawdzone ponownie przy Fix 1002):
  `ZS_WaitForDawn` (0x1005e760, pusta funkcja), `ZS_NavEval` (+`_Loop`, tylko edytor), `OnGateGuard` (0x10086cb0: co
  0,1 s czasu stanu `FUN_100295f0` – port robi to samo w `guardsUpdate`).
  - **[zgad]** `ZS_AnimalSleep` bez drogi do punktu → `ZS_Ambient` (jak `ZS_Monster`; koniec dojścia nieodczytany);
  - **[zgad]** `OnAnimalSleep` sprawdzane co 0,5 s, pion ± 400 cm; po pobudce z postawą 6 (Panic) port zostawia ucieczkę
    percepcji; reakcja silnika na `AssessTarget(7)` = atak portu;
  - **[nasze]** nowy cel przy zmianie `GetRoutineTime` (jak `planDay` ludzi), nie po 2160 s.
- **[zgad]** Stworzenia (Fix 700–703): `GetRandomNavigationPoint` – punkt losowy w kole na ziemi (nawigacji silnika
  nie czytamy); prędkość chodu 150 i biegu 450 cm/s (gra – ruch korzenia animacji); utknięcie 3 s kończy dojście;
  pliki ruchów EatGround/Warn/SleepGround szukane po nazwie akcji (pętla). Walka stworzenia o ciało z innym NPC
  (`OnEatBody_Perception` wobec innych) i polowanie na inne stworzenia (`AssessTarget` 14 Prey) – zostają silnikowi
  walki portu (tylko wobec bohatera).
- **Miasta i powstania (Fix 812–819 – z `Script_Game.dll`; zostało):**
  - **[zgad]** `FindSpawnPose`/`StartGoto` do gracza: dalecy członkowie miasta (do 10) nie idą sami, tylko dołączają do
    bitwy miasta portu (jej walczący szukają wrogów w całym mieście – nasze odległości z Ardei).
  - **[zgad]** Fix 1150: `OnRevolutionAttack` / `FUN_1000a070` dla obrońców napadu i powstania (Hamlar, towarzysze):
    „wróg” to druga drużyna walki portu zamiast `GetAttitude` 4–5; bez gałęzi strzelców (`FUN_10003240` == 1), bez
    podziału wrogów według rodzaju broni (2/3 najpierw) i bez celu z `PSFocus` gracza (port go nie prowadzi).
    Orkowie napadu wybierają cel dalej walką portu (bohater i drużyna 0 w 30 m).
  - **[zgad]** `ZS_Applaud` po `ZS_RevolutionSuccess`: gest rozmowy 2,5 s (długość stanu nieodczytana tutaj).
  - **[zgad]** `DeliveryAmounts` brakujące w pliku `.quest`: 1 (wartość domyślna nieodczytana).
  - **[brak]** `NotifyEnclave` powód 1 (`_AI_Excuse`) – port nie ma `_AI_Excuse`; spis zadań `gCQuestManager_PS`
    (zadanie 7 FollowNpc członka, za którym szedł gracz → 6 Lost) – `GetInstance` daje 0.
  - **[częściowo]** Muzyka `HandleMusicSituation`: rewolucja gra przy bitwie miasta portu (`battleAt`, nie przy każdym członku miasta w statusie 1); zwycięstwo od Fix 996 czeka na członka miasta w 30 m od gracza (jak w DLL), raz (MusicPlayed).
  - **[zgad]** Członkowie bez znalezionej encji miasta (GUID `Enclave` spoza plików z `gCEnclave_PS`): miasto ich sektora.
  - **[dane]** Fix 862: GUID miasta to własny identyfikator encji (`eCEntity::ReadV63` → `eCNode::Read`), zapisany
    przed jej nazwą i macierzami, więc należy do encji *za* nim (wcześniej port brał poprzednią: Ardea → „Vangard”).
    Sprawdzić w logu: `enclave GUIDs: … by the town's own ID before its matrices`, `enclave of Ardea_Orkboss: … -> Ardea`,
    `NotifyEnclave … reason 2 … = 1` i `IsDeadlyDamage PC_Hero -> Orc_GameStartRaider_* = 1`. Uwaga: zmienia też
    przypisanie wszystkich innych miast (liczby członków w linii `enclave members`).
  - **[zgad]** Fix 869: test z 12.12 pokazał, że wzór Fix 862 nie trafił żadnego miasta („0 by the town's own ID”), a
    GUID najeźdźców dalej szedł do „Vangard” (pierwsze wystąpienie GUID-u to odwołanie, nie własny identyfikator).
    Teraz port sprawdza wszystkie wystąpienia i bierze to, po którym macierze encji stoją 24–56 bajtów dalej. Okno
    jest nasze (zgadywane). Prawdziwy odstęp i odstęp z odczytanych flag są w logu (`enclave of Ardea_Orkboss: … [own ID
    …, matrices N bytes on (flags read give M)]`). Gdy N ≠ M, poprawić odczyt flag `eCEntity::ReadV63` i zawęzić okno.
  - **[zgad]** Fix 864: `PSCharacterMovement::IsJumping` = bohater nad ziemią i poza wodą (port nie odróżnia skoku od
    spadania).
  - **[brak]** `Attack Revolution` przy bossie: `NotifyEnclave` z powodem 1 (Fix 831 nadaje tylko powód 19).
  - Najazd na Ardeę: status 2 z `NotifyEnclave` kończy najazd (`freedKnown`); zostaje też nasz warunek „wszyscy
    najeźdźcy leżą” jako zapas.
- **Interakcje bohatera (Fix 832–839):**
  - Działa (z DLL): drzwi (`PS_Interact_Door`, `OpenAni` / `CloseAni` modelu), siedziska (`SitThrone`, `SitStool`,
    `SitBench`) i wyjście przyciskiem akcji (`ExitInteract`), fajka wodna, ognisko z oknem smażenia
    (`OnPlayerFryStack`), skarb pirata (łopata, kopanie, łup), przedmioty stanowisk (`AssureItems`), siła z głazu,
    liczenie kradzieży (`FUN_10060930`), `OnItemReceived` (Book_CPT), efekt strzały w ziemi.
  - **[zgad]** Klucze nazw w celowniku (`FO_SitThrone`, `FO_Door`, …): jak przy stanowiskach, polskie zapasowe nazwy są nasze.
  - **[zgad]** Kolizja otwartych drzwi: z ostatniej pozy animacji modelu (gra ma kontroler fizyki mobilnego obiektu).
  - **[zgad]** Nazwy plików ruchów bohatera (`_P0_<Akcja>_<Faza>_`, w stanie `_Ambient_Loop_` / `_Stand_Begin_`): szukane po
    nazwach, wybór w logu `hero interact motions`.
  - **[zgad]** `_AI_Action(DigGround, 10)`: 10 traktowane jako sekundy.
  - **[zgad]** `IsBasket`: po nazwie modelu skrzyni (nazwa encji nie jest czytana); tylko log, bo port nie ma efektów klatek ruchu.
  - **[zgad]** `GetGeneratedStackCount`: liczone są wszystkie stosy okna skrzyni.
  - **[zgad]** Strefa kradzieży: miasto strefy zamiast enklawy jej właściciela (`GetAIZoneOwner`).
  - **[nasze]** Okno smażenia: „Usmaż wszystko” zamiast wyboru ilości w `GUI2::OpenFry`.
  - **[nasze]** Brak `gCNavOffset_PS`: bohater używa rzeczy tam, gdzie stoi.
  - **[brak]** Przedmioty w rękach (miecz i młot, kij z mięsem, łopata, chochla, mikstura) nie są rysowane.
  - **[brak]** Kamera 5 i AIMode 6 interakcji.
  - **[brak]** Ponowne skradanie po `PS_Interact_End`.
  - **[brak]** Bohater nie zamyka drzwi (tak samo w DLL: otwartych nie używa). NPC nie otwierają drzwi.
  - **[dane]** `AssureItems` daje `It_Sword` przy kowadle oraz `It_Stick` / `It_Meat` przy ognisku, gdy ich brak (tak jest w DLL).
    Sprawdzić w grze, czy to nie są przedmioty-rekwizyty widoczne w ekwipunku.
  - `PS_Interact_Forge` i `PS_Interact_CarryStone*` w DLL nic nie woła.
  - Pochodni w ręce port nie ma. `PS_QuickUse`, `_AI_UseItem`, `_AI_TransferItem` i `BS_Book*` zostają w dotychczasowej
    postaci portu (nie przerabiane w tej paczce).
  - Rzucania przedmiotów (`OnItemTouchesCharacter` / `Item` są w DLL puste) nie ma.
- **`DropHandItems`** (Fix 784, 787, 788) działa dla zabitego,
  pokonanego (`Defeat`) i uśpionego (`ZS_MagicSleep`) NPC oraz bohatera (śmierć, `Defeat`, nieudany `It_Stollengrollen`): broń z
  prawej ręki i tarcza z lewej spadają, leżą jako przedmioty do podniesienia i są w zapisie. **[zgad]** kształt upadku (nie PhysX).
  Brak: drugiej broni w lewej ręce NPC (port zna tylko prawą), upuszczania przy `_AI_UseInventoryItem` innych przedmiotów NPC,
  `FUN_100247f0` / `FUN_10024c20` są osobnymi funkcjami (Fix 799), ale zerują tylko to, co port ma (stan zamrożenia, narzędzie pracy).
- **Ekwipunek i HUD (Fix 856–861):** według DLL działają:
  - bramka okien (`OnHUDHandleInput`, `PS_HUD`);
  - wymagania z premią jakości i umiejętnościami (`OnPlayerGetEquipBonus`, `CanEquip`);
  - obrażenia w oknie (`OnPlayerGetDamage`);
  - szybkie sloty (`OnPlayerAssignStackKey`, `OnPlayerUseQuickSlot`), mikstury (`OnPlayerPotionQuickUse`);
  - `OnPlayerCanTransfer`.

  Z analizy `ekwipunek.txt`:
  - **[zrobione, częściowo]** Wybór strzał i bełtów w kolejności z `FUN_10002af0`, komunikat `MissingItem`,
    nakładanie `ModAttrib` przedmiotów zużywalnych, blokada otwierania HUD podczas animacji jedzenia/picia,
    generowanie łupów skrzyń i ciał oraz podstawowe liczenie kradzieży i percepcja świadków już działają.
  - **[zrobione]** Przy założeniu łuku, kuszy, broni dwuręcznej, kostura, pięści lub specjalnej broni prawidłowo
    zdejmowana jest założona tarcza; tarcza nie daje się założyć do broni innej niż jednoręczna.
  - **[zrobione, ograniczone danymi]** Stworzenia bez broni z zestawu skarbów dostają ukryte statystyki broni
    naturalnej (`Fist`, `TrollFist`, miecz demona lub topór ogra), jeśli jej szablon znaleziono w danych gry.
    Znalezionych statystyk broni nie zastępuje fallback, gdy nie udało się załadować jej modelu; brakujący
    `DamageType` jest jawnie logowany, a istniejący typ obrażeń pozostaje bez zmian.
  - **[brak]** Dwie bronie jednoręczne z `Perk_1H1H_1`: model ekwipunku i walka obsługują tylko jedną broń oraz
    tarczę; nie znamy pełnej tabeli kompatybilności `FUN_10002d30`.
  - **[brak]** Losowe narzędzia niewolników/robotników przy aktywacji enklawy: brakuje potwierdzonego warunku
    wyzwolenia tego `AssureItems` i źródłowego generatora losowego; rutynowe narzędzia pracy są już rysowane.
  - **[brak]** `PS_MagicPotion` dla mikstur z czarem; zwykłe modyfikatory przedmiotów są stosowane, ale nie odtwarzają
    osobnego stanu mikstury magicznej.
  - **[częściowo]** Łupy czytają `TreasureSet1..5` i zakres `MinTransferStacks..MaxTransferStacks`; rozkłady
    `Mining`, `Pickpocket` i handlowe mają osobne ścieżki, ale nie zweryfikowano wszystkich pozostałych rozkładów
    w `GeneratePlunderInvFromTreasureSets`.
  - **[częściowo]** Liczniki enklaw i ostrzeżenia straży są przekazywane skryptom gry, gdy DLL jest dostępna;
    progi i eskalacja do statusu przestępcy nie mają niezależnego fallbacku portu.

  Zostało:
  - **[brak]** Osobne okno mapy (`PlayerOpenMap`, strona 1): port otwiera Dokumenty; mapa jest widoczna na stronie
    zadań, ale jej osobny układ wymaga porównania ze zrzutem z PC.
  - **[częściowo]** `OnToggleQuickSlots` (0x1006ca70: tylko `GUI2::ToggleQuickSlots`): od Fix 1003 opcja „Pasek szybki: widoczny/ukryty” (Sterowanie, `quickbar=` w `settings.ini`) chowa pasek i jego dotyk; na PC jest to klawisz, na telefonie nie ma przycisku na ekranie (decyzja o układzie – do ustalenia).
  - **[brak]** Klawisze mikstur 0x2d–0x2f: `potionQuickUse` jest tylko w konsoli (`OnPlayerPotionQuickUse 0..2`), bez
    przycisku na ekranie.
  - **[brak]** `IsFrozen` bohatera w bramce okien (port nie ma zamrożenia bohatera), `PS_StopForMenu` bez czekania
    500 ms (ekran i tak zatrzymuje bohatera), kamera w trybie 5 i `AIMode` 6.
  - **[brak]** `PS_HUD_Equip` / `PS_HUD_UnEquip` (`LastWeaponConfig`, `_AI_EquipInventoryWeapons`), kostur w slocie 1
    (`_AI_TransferItem`), pochodnia i pięść na szybkim slocie, druga broń 1H (`Perk_1H1H_1`).
  - **[brak]** `SplitStack` przy przypisaniu do slotu: port trzyma sloty po nazwie szablonu, nie po stosie.
  - **[zgad]** Bit jakości 0x80 (premia −10 do wymagań, +10 obrażeń): nazwa nieodczytana.
  - **[zgad]** Czar runy nauczony: `G3A_Skill_<Spell_X>` z nazwy `It_Spell_X` albo `Spl_X` (port nie ma listy
    `HasLearnedSpell`); duch podróży duszy otwiera okna (czy ma status 0x10 – nieodczytane).
  - **[zgad]** Upadek w bramce okien: `!onGround` bohatera (także w skoku).
- **Rozmowy (Fix 841–846):** warunki 1, 23, 30, 34–39, 40–53 i polecenia strażnika/szefa (`_AI_SayGuardNews`,
  `_AI_SayCrimeInvestigation`, `_AI_SayBossNews`, `_AI_Excuse`, `_AI_Bribe`, `GetGuardAttackReason`) według DLL.
  - **[brak]** `Set{Sleeping,Working,Relaxing}Point` (29–31), `DoLoot` (44): tylko w logu – port nie zna punktów
    rutyny postaci, a okna łupu w rozmowie nie ma. (`OpenDoor` od Fix 1132.) `Wear` postaci (nie bohatera)
    też tylko w logu.
  - **[częściowo]** `PSInfoManager::ChildMode` (po udanej wymówce/łapówce false): DLL importuje tylko zapis (notowany); port nie ma trybu rozmów podrzędnych,
    po rozmowie i tak wraca do wszystkich wyborów.
  - `AddQuestLog`: wpisy są odkładane do `OnEndInfo` i dzielone po `#`; dokładna obsługa nietypowych pustych części
    pozostaje do potwierdzenia w DLL.
  - **[zgad]** `CanAttack` bez DLL: przyjmowane true (warunek Animal 36 wtedy zamknięty, `EndDialogTimestamp`
    zapisywany po każdej rozmowie). `HasGuardNews` bez DLL: Type 1 i poziom kradzieży lub morderstw > 0 (bez
    `IsGuard` i bloku SVM `GuardAndBoss`).
  - **[zgad]** Napisy kwestii SVM w rozmowie: klucz tekstu z nazwy próbki, potem `SVM_<głos>_<klucz>`,
    `SVM_<klucz>`, sam klucz (`gCSVMManager::GetStringID` nieodczytane do końca); długość z `.xlip` albo z tekstu.
  - **[zgad]** `FUN_1000ba50` (najwyższy poziom przestępstw strażnika) bez sprawdzenia bloku SVM `GuardAndBoss`.
- **[częściowo] Interpreter – importy silnika (Fix 865–868, 997):** `x86check` (874 funkcje skryptów na sucho) pokazuje
  114 brakujących funkcji silnika (Fix 997; wcześniej 127; starsze liczby 142/187 są nieaktualne); w całej tabeli
  importów `Script_Game.dll` (943) bez funkcji hosta zostaje 466 (`x86check DLL --unbound`; większość to konstruktory
  `bCObjectRefBase`, stany `ZS_*` / `PS_*` liczone natywnie w porcie i telemetria). Od Fix 997 wartość, którą skrypt zapisał do
  właściwości piszącej tylko skryptami (`PSNpc Ransacked`, `DefeatedByPlayer`, `ManaUsed`, `LastDistToTarget`,
  `PSRoutine StatePosition` / `TaskPosition` / `CommandTime`, `PSNavigation IsOnDestination`, `PSDamage DamageAmount` /
  `DamageHitMultiplier`, `PSPlayerMemory BookOf*` / `TalkedTo*` / `LPAttribs` ...), jest czytana z powrotem przez getter
  (na encję; 0 przed zapisem; przebieg na sucho nic nie zapisuje). Nadal bez semantyki (potrzebny stan silnika, nie
  zgadujemy): `PSRoutine::GetStateTime` / `GetTaskTime` (rosnący czas stanu), `gCScriptAdmin::RunScriptFunction`,
  `Entity::Spawn` / `FindSpawnPose` / `PSInteraction::SetOwner` (przywołania liczy port sam), `PSNavigation::GetGotoStatus` /
  `StopAIGoto` / `SetCurrentDestinationPoint`, `PSCharacterControl::IsPressed` / `PressedKey` (klawisze), `PSInventory`
  zestawy skarbu / `HoldStacks` / `EquipStackToSlot`, `PSItem::IsRobe` / `GetGoldValue`, `PSMagic` właściwości szablonu czaru,
  `PSQuestManager::OnNPCKilled` / `RunQuest`, `bCUnicodeString` (konstruktory, `Format`, sklejanie).
- **[zrobione, nie sprawdzone z DLL] Fix 947:** wiązania `GUI2::GetActivePage` / `IsAnyPageOpen` (strona z `Viewer::gamePage`) i
  `PSCharacterMovement::GetLastMovementMode` (tryb przed ostatnią zmianą, tylko bohater; ludzie 0). Brakujących funkcji silnika
  (`x86check`, 874 skrypty na sucho): 142 → 134 (`GUI2::IsMenuOpen`; Fix 948: `PSDamageReceiver` HitPointsMax / StaminaPoints / StaminaPointsMax, `PSPlayerMemory IsConsumingItem`, `GUI2::ShowCrossHair`); sprawdzone na DLL: wiązania i skrypt `PlayerOpenInventory`
  czytają stronę (`X86_PAGE`). **[zgad]** które ekrany portu to „menu” gry (strona 0x11) i że zakładka
  dokumentów to strona Map/Book/Letter ostatnio otwarta. Fix 948: stamina osoby – port jej nie trzyma, odczyt liczy się jako brak funkcji silnika (0); `IsConsumingItem` czyta wartość zapisaną przez skrypt, a bez niej animację jedzenia portu; `ShowCrossHair` tylko zapisane (celownik rysuje port). **Fix 951:** odczyty stosów bohatera (`PSInventory` GetAmount, GetQuality, FindStackIndex, GetSlotFromStack ...; indeks = miejsce w torbie, złoto poza stosami **[zgad]**, `IsMissionItem`/`IsPermanent` zawsze false **[zgad]**). **Fix 952:** `DeleteItems`, `DeleteStack`, `SetAmount`, `CreateItems` dla bohatera (tylko gdy działa skrypt). **[brak]** `ConsumeItems` (port ma własną ścieżkę jedzenia/mikstur; dublowanie podwoiłoby efekt), `EquipStack`, `UnEquipStack`, `EquipStackToSlot`, `SplitStack`, `MergeStacks`, `HoldStacks`, `AssureItemsEx`..., stosy postaci (poza liczbą), `PSItem::IsRobe`/`GetGoldValue`. Dalej brakuje m.in. `PSRoutine::GetStateTime` / `StatePosition`
  (port nie prowadzi stanów `ZS_*` w interpreterze), `Entity::Spawn` / `FindSpawnPose` / `PSInteraction::SetOwner`.
- **[zgad] Tryb ruchu (Fix 867):** port zna tylko tryby bohatera: spadanie 13, pływanie 7, brodzenie 10, skradanie 2;
  na lądzie zwraca 0 (wartości chodu i biegu w `gECharMovementMode` nieodczytane), u ludzi zawsze 0.
- **[zgad] Modyfikator atrybutów (Fix 865):** `GetModifier` atrybutu = suma ModAttrib noszonej biżuterii (port wlicza je
  do `attr.*`); modyfikatory z mikstur i perków port wlicza wprost do wartości bazowej.
- **[dane] Bariera magiczna:** raport `skan.py` (Fix 966) pokazał **jedną** encję `gCMagicBarrier_PS` w całej grze: `Shape` 0
  (`gEMagicBarrierShape`, jedyna wartość), `Thickness` 500, skrypty `OnEnterMagicBarrier` (0x1005ebb0: żywy, nie martwy – `eff_magic_barriere`),
  `OnLeaveMagicBarrier` (0x1005ec90: `StopRuntimeEffect`), `OnInMagicBarrier` (0x10056a80, pusty) i `OnToucheBarrier` (0x1005ed60: żywy – `FullStop`,
  `ZS_Stumble`, efekt `eff_touch_magic_barriere`). Leży przy Vangardzie: model `Objects/Misc/Objects_Buildings_G3_Myrtana_Vanguard_Magic_Barrier_01.tple`
  (`G3_Myrtana_Vanguard_Magic_Barrier_01.xcmsh`, siatka kolizji `.xnvmsh`) w węźle `G3_Myrtana_City_Vangard_Magic_Barrier_01_SpG.node`.
  `Game.dll`: `gCMagicBarrier_PS::OnTouch` (0x100d3460) wołane przy zetknięciu fizycznym encji z interfejsem 0x1e (postać) – wtedy skrypt
  `OnToucheBarrier`; `Create` jest ogólne. Port tego nie ma, bo brak w nim zetknięć z siatką kolizji jako zdarzenia i nieznane jest użycie
  `Thickness` 500 (granice wejścia/wyjścia). Do wdrożenia trzeba: pozycji z węzła (da `g3node.py` / `loadSectorObjects`), ustalenia z `Game.dll`,
  jak `Thickness` buduje objętość wejścia (`OnEnter/OnLeave`), i wywołania z kolizji bohatera/NPC – bez tego byłoby zgadywanie.
- **Zdarzenia silnika (Fix 847–855) – zostało:**
  - **[brak]** `OnResetPlayer` (`0x100aff20`: czyści trzy zestawy zadań/celów przez `FUN_10035660/36440/35e10`, AIMode 0, `ForceGroundAlignment` wył., `ContinueRoutine`; w porcie bez wyzwalacza), `OnCheatDefeat` (`0x100ab120`: FullStop, cel pusty, zadanie `ZS_Unconscious` dla gatunku 0 i 5, inaczej `ZS_RagDollDead`; brak polecenia
    konsoli), `ZS_Land` (akcja 0x3c, `ZS_Talk` przy rozmowie), `IsFirstPersonCameraAllowed` (port bez kamery 1. osoby),
    `GetAniStateByAction` (silnik portu ma własne stany ruchu), `OnExit_Gorn` (`0x100b1620`: tylko ustawia `ExitROIScript` na pusty ciąg; port nie ma ROI ze skryptem wyjścia), reszta `OnTouchDamage`
    (wybór trafionego przy dotyku ostrza), ostrzeżenie `GO_ArenaWarning` z `OnEnterArea` dla NPC (arena portu ma swoje).
  - **[zgad]** `GetDCCRadius` (Fix 1144) służy omijaniu postaci w drodze (`moveTo`); rozpychanie ciał w kontakcie
    zostaje na `personRadius`. Zgadywane: suma kół obu, mnożnik punktu ominięcia 1,1 (`DAT_10308048`), pas ± 2 m.
  - **[zgad]** strefa, w której stoi postać: `World::navZoneAt` (najmniejsza `gCNavZone_PS`, tolerancja wysokości 400 cm
    nasza); `Respawn` bez `CanEvade` (wolne miejsce przyjęte) i bez sprawdzenia wody; czas śmierci nie jest zapisywany
    w stanie gry (po wczytaniu liczony od nowa); zadania typu 8 z celem, który nie jest strefą: dalej nasze 7 m.

- **[nasze]** Sterowanie bohaterem: własne (ekran dotykowy), bez `OnPlayerGameKeyPressed` i jego funkcji (`OnPlayerAction`,
  `OnPlayerSneak`, `OnPlayerJump`, `OnPlayerSelectWeapon` …). `OnPlayerUseQuickSlot` i `OnPlayerPotionQuickUse` – Fix 858–859.

## Percepcja i skradanie (Fix 643–648)

- **[brak]** Fix 1131: percepcja NPC–NPC (kto widzi walkę dwóch NPC poza bohaterem) i harmonogram `AssessActivePerception` –
  w `Game.dll` brak napisów harmonogramu; 0,5 s i 20 m portu są nasze. `AssessPlayer`/`AssessCmdFollow`/`AssessPrey` to pusta
  funkcja 0x10056a80 – nie ma czego przenosić. Nadawca `SendPerceptionCmdAttack` (0x10031ff0) nieznany.

- **[zgad]** Prędkość skradania 160 cm/s tylko awaryjnie, gdy brak plików ruchu. Z plikami: 150 cm/s z nazwy
  `Hero_Sneak_None_None_P0_Move_Walk_N_*_150` (nazwy potwierdzone listą `lista_SNEAK`).
- **[brak]** Skradanie z zaklęciem w ręce (`Hero_Sneak_None_Cast`, `Staff_Cast`): port nie ma `PS_Magic` z dobyciem runy. Pochodni
  i kostura bohater nie nosi z własnymi ruchami (kostur gra jako broń 1H); zestawy skradania są podpięte (Fix 792).
- **[zgad]** Skradanie z wyciągniętym mieczem (`PS_Melee_Sneak` 0x100809c0, AniState 4): zestawu `Hero_Sneak` 1H/2H gra nie ma,
  port gra chód wyciągniętej broni z prędkością skradania. Tabela póz broni `DAT_10118ac0` jest wypełniana w czasie działania, w
  dekompilacji nie ma zapisu do niej (Fix 800: nieodtworzona; poza po `gEUseType` rozpoznaje port). Stała `_DAT_101074cc` tylko w logu.
- **[częściowo]** Parada magii kosturem bohatera i maga NPC (`gEClass` 1) jest obsługiwana od Fix 892/895.
  Opcja +0x1ea: sprawdzone (Fix 955) – `AssessHit` czyta ją tylko przy sile ciosu, ochronie jako liczbie, połowie obrażeń areny i regeneracji; parady magii (kostur) nie dotyczy. Dotyczy wyboru `Cast`/`PowerCast` gatunku 6 (`FUN_10052a10`, zrobione).
- **[nasze/zgad] Ciosy specjalne `PS_Melee` (Fix 794-798):** silnik ma `PierceAttack`, `HackAttack`, `SimpleWhirl`, `WhirlAttack`,
  `FinishingAttack` (koszty, opóźnienia `OnAI_*`, parady). Dotyk: przycisk ataku przytrzymany z parowaniem (> 100 ms) to
  Pierce (1H) / Hack / Finishing, krótkie dotknięcie to zwykły cios; Hack puszczony w 0,2 s to Whirl - **mapowanie jest nasze**
  (w grze to klawisze). **[zgad]** gra nie ma plików `HackAttack` - używamy ruchu `PowerAttack`; fazy `WhirlAttack` (Raise + Hit)
  i `SimpleWhirl` (Hit) czytane z nazw plików, nie z ciała `_AI_WhirlAttack`; `SimpleWhirl` z `PowerAttack` (dwie bronie 1H)
  nie jest wysyłany (port nie ma drugiej broni 1H); `ZS_PierceStumble` (reakcja na Pierce) i `ResetOnUntouch` wirowania
  nie są przeniesione. Wybór ciosów przez NPC (`SelectCombatMove`): Fix 769.
- **[nasze]** `kindParades` (fight.cpp): kto w ogóle trzyma parade – lista rodzajów. W grze rozstrzyga `IsInParadeMode`
  (AniState 4 + poza `IsInParadePose`) i `IsInFistMode`; poza główna (`GetPrimaryPose`) nie jest w porcie liczona z rąk.
- **[zgad]** `ZS_FetchWeapon` (Fix 801): NPC idzie po broń zwykłym krokiem (nie walczący; limit 40 s jest nasz). Czas `Entity::Decay`
  broni Demona: w `Engine.dll` zanik jest bez licznika czasu (zbiór właściwości od razu oznaczony jako zanikający), więc znika
  od razu (Fix 802). Efekt `eff_creature_<szkielet>` z `PipiStumble`
  (nazwa po rodzaju; nie znaleziono pliku). `ZS_MagicHypnosis` nie istnieje w porcie.
- **[brak]** `Hero_Sneak_*_Ambient_Loop` nieużywany (port stoi w `Move_Stand`).
- **[zgad]** Gest „warn” w `ZS_Threaten` to nazwa animacji zadania. Gra woła `gEAction` 121 Warn, nazwa ruchu
  nieodczytana.
- **[nasze]** `AssessActivePerception` co 0.5 s tylko do 2000 cm od bohatera. Gra woła ją z pętli stanów dnia każdej
  postaci w ROI. Strażnicy bram są pominięci (zostają w `guardsUpdate`).
- **[brak]** Nieprzeniesione:
  - stan bohatera `PS_Ranged` (gałąź `Perk_Sneak_2` u stworzeń);
  - efekty statusu 0x40/0x80;
  - reakcje percepcji wobec innych postaci (sloty liczy DLL, port wykonuje tylko te wobec gracza i przy czarach).
- **[zgad]** `ZS_RansackBody` (przeszukiwanie ciał, `world.cpp`): kto przeszukuje (przyjaciele bohatera, ludzie Ardei,
  towarzysze), jakie ciała (ludzie i orkowie z drugiej strony), zasięg 15 m, 3 s na kolanach i ruch klęczenia z
  modlitwy (nazwa ruchu `gEAction` 66 nieodczytana) – nasze.

## Oświetlenie i pogoda

- **[zgad]** Spadek światła punktowego z odległością (`(1 − d/Range)²`) i migotanie pochodni – nasze; `Effect`
  (`eEDynamicLightEffect`), `EffectPhase/Period`, `SpecularColor`, `CastShadows` świateł nieczytane. Statyczne
  światła (`eCStaticPointLight_PS`) gra wypala w oświetlenie modeli – port liczy je jak dynamiczne.
- **[dane]** Właściwości szablonów świateł i efektów dynamicznych pozostają niepotwierdzone bez dostępu do DLL i danych
  `.pak`. Nie wpisano sztucznie `EffectPhase`, `Period`, `SpecularColor`, `CastShadows` ani kolorów i zasięgów
  pochodni: potrzebne są logi szablonów i porównanie z PC.
- **[dane]** Jasność Reddock (jaskinia): po strefach pogody (Fix 546) porównać z PC; potem skala 0,4.

- **[zgad]** Strefy pogody (Fix 546): kolejność według objętości z promienia / rozmiaru (gra: pudełko encji), stan
  bazowy strefy bez `WeatherEnvironment` = stan krainy (odczyt `FUN_10290340` niepewny). Gdy log nie ma linii
  `weather zone at …`, strefy leżą w plikach, których port nie czyta – poprosić o listę plików z `eCWeatherZone_PS`.
- **[zgad]** HDR (Fix 550): nie wiadomo, czy gra na PC ma HDR włączony (`EnableHDR`, opcje) – port zawsze mapuje tony
  z `IP_HDRI.fx`. Bloom (`IP_MaskHighLights`, `BloomImage`) nierysowany. Ogień i cząsteczki (`fire.frag`,
  `particle.frag`) bez mapowania tonów. Sekcja `ge3.ini` wartości `Render.HDR*` przyjęta jako `Engine.Setup`.
- **[zgad]** Efekty (Fix 557): opcja jak suwak Bloom gry (0 wył., 1 Bloom, 2 HDR); bloom nierysowany, więc „Bloom”
  = obraz bez mapowania tonów (`PS_Bloom`: tylko saturate). Nie wiadomo, czy przy wyłączonym HDR silnik zmienia
  natężenie świateł – port bierze te same wartości. Domyślnie HDR (preset `VeryHigh`; `High` i `Medium` mają Bloom 1).
  `ColorGrading` = 0 we wszystkich presetach `ge3.ini` gracza – tablica kolorów `G3_Color_LUT_*` nieprzeniesiona.
  Rampa gamma bez suwaka gamma (g = 1), nie obejmuje HUD ani ognia / cząsteczek.
- **[zgad]** Osie BackLight / SunLight półkuli (Fix 548/551) przybliżone kierunkiem słońca; GroundLight (encja
  `eCHemisphere_PS`) nieczytany. Skybox gry (`ge_skydome.fx`) nieprzeniesiony – niebo portu.
- **[brak]** Światło wypalone w wierzchołkach siatek świata (`vCol1.rgb × 4`, `XFX_VERTEXLIGHTMAP`) i światła statyczne
  obiektów z AO wierzchołka – port liczy światła statyczne jak dynamiczne (spadek z `ge_default.fx`, AO = 1).
  Do sprawdzenia, który strumień koloru siatki to `vCol1`.
- **[brak]** Cień własny przy mapach normalnych (`saturate(4·N·L)`), specular (`CalcPhongSpecular`), rim light.
- **[brak]** Z `WeatherStates.g3ws` nieużywane: kolor odbić (specular), FogStart/FogEnd (mgła portu dalej od zasięgu
  rysowania), chmury (grubość, kolor), Glow.
- **[zgad]** Kształt łuku słońca i księżyca portu (gra: nachylenie 60°/50° względem encji `World_MCP`); czas zgodny.
- **[dane]** Encja opadów `eCPrecipitation_PS` (tekstura, kafelki, kostka, kierunek): port szuka jej w plikach
  świata (`.wrldat`, `.wrldatasc`, `.wrl`, `.lrentdat`); gdy nie znajdzie (linia `weather: precipitation entity not
  found`), krople są białe z alfą 0,5 (nasze). Wtedy poprosić o `python probki.py swiat "\.wrldat$" "\.wrldatasc$"`.
- **[zgad]** Ziemia pod opadami szukana pionowo (`groundHeight`), gra śledzi promień wzdłuż `Direction`.
- **[brak]** Burza piaskowa Varantu i mgła: stany bez cząsteczek (tylko dźwięk wiatru) – gra ma tu pewnie mgłę i
  chmury, których port nie rysuje.
- **[zgad]** Klimat materiału kroków (efekty `eff_step_*`) dalej według krainy, nie z pogody.

## Dźwięk

- **[zgad]** Strefa wody: parser odczytuje `RadiusOffset` i `SquareRadius` z komórek; port przelicza
  `SquareRadius` pierwiastkiem na promień. Wzory i progi dźwięków pochodzą z `UpdateWaterSounds`
  (Game.dll 0x101bab90); trzeba potwierdzić w logu telefonu odległości i poziomy `water_coast_01.ogg`,
  `water_oceanwaves_01.ogg` oraz `water_river_01.ogg`.
- **[zgad]** Muzyka (Fix 567–570): głośność 0,4 (opcja głośności muzyki gry nieodczytana).
- **[częściowo]** Muzyka miast: `gCEffectCommandMusicTrigger` z `g3.efm` trafia teraz do sekwencera; lokacja
  `cityAt` nadal jest ustawiana co klatkę jako fallback. Zwycięstwo (`TriggerVictory`) przy uwolnieniu miasta
  nadal wynika z historii portu, a nie stanu enklawy 2 i `MusicPlayed`.
- **[brak]** Polecenia rozmów `PlayMusic` / `SaySound`: obsługi nie znaleziono w DLL (napis tylko w `Script_Game`).
- **[nasze]** Muzyka menu: osobny utwór `myrtana_title_day_01.ogg`, nie przez sekwencer (gra: lokacja `myrtana`,
  sytuacja `title`). Stare pętle muzyki w `Ambience` grają tylko bez `g3.mul` / dekodera Ogg.
- **[zgad]** Głośność dźwięków otoczenia: `Volume × MinDistance / odległość` – nasza interpretacja wygaszania FMOD.
- **[nasze]** Stare tła portu (dzień, noc, wiatr) i losowe ptaki – grają tylko bez `g3.ams`; do usunięcia, gdy
  `g3.ams` zawsze działa.
- **[brak]** Dźwięk pływania `eff_ani_swim_sound_01` (wyzwalacz w DLL nieodczytany; nie dodano zgadywanego czasu).
- **[zgad]** Upadek (Fix 521, 636): wzór i gałęzie z `OnMovementModeChanged`, ale czas spadania wynika z naszej
  grawitacji `kGravity` = 2200 cm/s² (grawitacja gry jest w `Engine.dll`/PhysX, nieodczytana). Od której wysokości
  boli – sprawdzić na PC. `ZS_Acrobat` bez ruchu (akcja 0x3c ruchu walki, nazwa nieodczytana); efekt stanu 0x80 i
  gatunek 0x17 pominięte.
  - (Fix 1037) **[zgad]** Spadanie bez skoku: grawitacja 981 cm/s² (skok dalej 2200, aż zejdzie 50 cm poniżej
    miejsca wybicia). **[zgad]** Grunt bardziej stromy niż 70° to urwisko: bohater spada, zamiast się zsuwać, a
    upadek liczy się od początku spadania (silnik gry: PhysX, nieodczytany). `ZS_HeavyLand`: `Fall_Hit` z DLL
    (GetAni akcja 0x3c, faza 3); **[zgad]** po nim `Fall_Recover`.
- **[zgad]** Pływanie (Fix 522, 637): bohater trzyma się tak, że węzeł głowy w pozie pływania jest na powierzchni;
  wynurzanie/zanurzanie 300 cm/s – nasze. Na co działa `SlowModifier` przy brodzeniu – port mnoży prędkość lądową.
  Kamera nad wodą – nasza. Broń chowana przy wejściu (`HoldStacks(-1,-1)`); że nie da się jej wyciągnąć w wodzie –
  nasze (obsługa klawiszy w `PS_Swim_Loop` nieodczytana). Gaszenie płonącego (`eff_magic_firespell_target_01`) i
  utrata pochodni – port nie ma płonięcia ani pochodni w ręce. Zanurzenie mierzone jako głębokość wody
  nad dnem pod bohaterem (gra pyta encję wody, pole +0x18c – odczyt niepewny).
- **[zgad]** Głazy orków (Fix 523, 642): kolejność Tilt → Hold → Lift potwierdzona; kolejność faz Begin/Loop/End – po
  nazwach; głaz się nie rusza (ruchy `_I_` głazu nieodtwarzane); `FO_OrcBoulder` jako nazwa – zgadnięty klucz.
- **[zgad]** Zsuwanie (Fix 638): przyspieszenie na zboczu z `kGravity·sin(kąt)` (gra: PhysX), bez wygładzania skali
  (`GroundSlopeTransInertia`), efekt odnawiany co 0,4 s w miejscu bohatera. Ruch zsuwania wybierany po nazwie pliku
  (`slide`, `front`) – sprawdzić w logu `hero slide motions`. Gdy szablon bohatera nie ma kątów – brak zsuwania.
- **[brak]** Ruchy czynności (Fix 641): żyła rudy, kłoda, bęben, ruszt, beczka, tablica – bohater tylko się obraca,
  efekt (ruda, zdarzenie gry) od razu; nazwy ruchów akcji nieodczytane. Klucze nazw `FO_PickOre`, `FO_SawLog` … –
  zgadnięte (inaczej polskie). `UsedByPlayer` żyły zapamiętane jako `G3A_Used_<id>` w zapisie.
- **[brak]** Ognisko (`PS_Interact_Campfire`: `It_Stick` + `It_Meat`, `GUI2::OpenFry` – ekwipunek w trybie smażenia),
  skarb pirata (`PirateTreasure` 87: `It_Shovel`, `GeneratePlunderInvFromTreasureSets`), siedziska (tron, stołek,
  ławka), fajka wodna – bohater ich nie używa. Kuźnia (58) i posłanie (75) nie mają gałęzi gracza w `PS_Interact` –
  port nadal kładzie bohatera na posłaniu (75) – do sprawdzenia na PC.
- **[zgad]** Wytrych (Fix 520): animacja otwierania zamka (`gEAction_Lockpick` = 100) nieodtwarzana – bohater klęka
  jak przy zwykłej skrzyni; `FUN_10032a90` (czy ktoś widzi włamanie) pominięte.
- **[brak]** Kto uruchamia `eff_voi_fight_stumble_01..03` (stęknięcia przy zachwianiu) i `eff_ani_eat_*`/`drink_*`:
  tych nazw nie ma w `Script_Game.dll` ani `Game.dll` – pewnie zdarzenia ruchów `.xmot`, nieczytane.
- **[brak]** Przerwy między kwestiami SVM według rodzaju (0x1000bc20: kategorie z różnymi czasami) – nieodczytane,
  port mówi każdą.
- **[zgad]** Głębokość pływania i brodzenia z szablonu bohatera (Fix 639: `SwimDepth`, `StepHeight`); gdy go brak –
  200 / 65 cm z większości szablonów. Powierzchnia wody = części modeli z materiałem wody (po nazwie materiału: `water`, `ocean`, `river`) – nasze.

## Efekty i cząsteczki

- **[zgad]** `drawFires` – zgadywane płomienie, używane tylko gdy brak mapy efektów.

## Walka – śmierć, ogłuszenie, dobijanie

- **[częściowo]** Dobijanie leżących: port obsługuje `_AI_FinishingAttack` dla nieprzytomnego własnego celu NPC
  przy potwierdzonych powodach 12/13/19/20 (`HasAttackReasonToKill`, 0x100103b0) oraz akcję `FinishingAttack` (15).
  Powody 10/11 zależne od `GetZoneAttitudeToPlayer` pozostają **[dane]**.
- **[nasze]** Fix 914: po powaleniu bohatera (`ZS_Unconscious`) wszyscy, także z `HasAttackReasonToKill`, kończą walkę i wracają
  do rutyny (na PC nikt go nie dobija, nagrania użytkownika). Port nie ma `FinishingAttack` na bohaterze; powód, dla którego
  `HasAttackReasonToKill` wychodzi tu na tak (nastawienie stref?), nieustalony.
- **[nasze]** Fix 1068/1069: wczytywanie komórek po kawałku (ok. 4 ms na klatkę), pliki siatek, materiałów i obrazków oraz
  postaci czytane i rozpakowywane w tle. Na wątku głównym zostaje rozbiór obrazków (mipy), budowa buforów i wysyłka do
  karty; drzewa (`.spt`), animowane obiekty (`.xact`) i włosy/brody postaci nadal czytane na miejscu.
- **[brak]** Fix 1063: bohater, skrzynie i drzwi nadal animowane na procesorze (tylko NPC na karcie graficznej).
- **[zgad]** Fix 1062: głowa z kośćmi twarzy pokazywana na czas kwestii (ruch ust), nie od `StartFacialAnimation` gry
  (kiedy dokładnie skrypty ją wołają – nieodczytane). Bohater nadal ma zawsze głowę animowaną (`makeHero`). Zgadywanie głowy animowanej z nazw (Fix 1014, 1026) i numeru wariantu z nazwy części
  (Fix 1016) zostaje tylko dla postaci bez części głowy z `eCVisualAnimation_PS`.
- **[zgad]** Fix 906: wariant skóry twarzy NPC jest odrzucany, gdy jego alfa nie przypomina maski otworów na oczy
  obrazu bazowego (próg: różnica udziału przezroczystych tekseli > max(2 pkt, ½ udziału bazowego)). Prawdziwa reguła
  gry (jak wariant dostaje oczy i brodę) nieodczytana; sprawdzić w logu liniami `face variant` i `head part:`.
- **[brak]** Pełne `Defeat` (0x10027510) po ogłuszeniu: zresetowanie celu, odzyskiwanie broni, okrzyk `BattleWon`.
- **[brak]** Korekta lidera drużyny, wyjątek Talchefa przy `Kill`. (`DefeatedByPlayer` i `GiveXP` przy ogłuszeniu: Fix 1129.)
- **[brak]** Fix 1146: `ZS_Hailstorm_FadeIn` tworzy `Wth_Hailstorm` przy graczu także dla burzy rzuconej przez NPC –
  port tworzy strefę pogody tylko dla czaru bohatera. Strefa w DLL zjeżdża w pionie (`MoveTo` pozy gracza przesuniętej o
  wektor `DAT_1011977c` × pozostały czas); port przenika ją współczynnikiem mieszania (wektor nieodczytany).
- **[zgad]** Fix 1130: `MemorizePlayerCrime(…, 2)` w `Defeat` sprawdza powód ataku pokonanego zamiast powodu bohatera (port go nie prowadzi).
- **[brak]** Fix 1129: `Defeat` – `CombatState` 0 pokonanego, `CleanUpPlunderInv` (0x1001c380) po ogłuszeniu, `EnableStatusEffects(4,false)` przy powodach 0/15/17/18.
- **[zgad]** Arena (Fix 683): 20 s leżenia i +15 życia na sekundę według `AttackReason` 18 z `SendToArena` (gra patrzy
  na `LastPlayerAR` 0x12, którego port nie prowadzi).
- **[częściowo]** Fix 682: zwykły cios nie trafia leżącego nieprzytomnego (`ZS_Unconscious`), a `FinishingAttack`
  (akcja 15) zabija wyłącznie nieprzytomny cel. Zwykłe siedzenie (`ZS_SitKnockDown`) nie wystarcza. Strzały nadal
  trafiają leżących.
- **[brak]** Osobne animacje `ZS_Unconscious` (LieKnockOut), `ZS_LieKnockDown`, `ZS_PiercedKO` – port używa jednego
  powalenia (siadanie i wstawanie).
- **[częściowo]** Czary w `AssessHit` (Fix 1148): `IsDeadlyDamage` dla czaru sprawdzone (0x1002aeb0: zabija, chyba że
  `CanBeKilled` fałsz – jak w porcie); `FUN_10007250`, siła × 2 pocisku czaru NPC, ścieżka 3 × 2 – zrobione. Brak:
  trudny poziom dla pocisków-przedmiotów (0x1002c7xx: `ftol` wartości nieodczytanej), wzór alternatywnego balansu dla
  czaru obszarowego humanoida NPC od poziomu 2 (`DAT_10107768`, `DAT_101075a0`), `GetPlayerSkillDamageBonus` dostaje
  w DLL cios już podwojony przez `FUN_10007250` (port liczy go od obrażeń broni). **[zgad]** typ obrażeń 0 (None)
  traktowany jak 1 (DLL: 0 = brak obrażeń; broń portu bez odczytanego typu mogłaby stać się nieszkodliwa); ogień na
  gatunki 22, 48, 52 wpada w DLL w gałąź lodu (brak `return` – czytane dosłownie: ogień na golema ognia × 2);
  zamrożenie ofiary ciosu wręcz nie jest przekazywane (tylko pociski i czary).
- **[zgad]** Nastawienie liczy `GetAttitude` z `Script_Game.dll` (Fix 561), ale z danych portu. Przybliżone są:
  miasto postaci (z nazwy sektora zamiast pola `Enclave` szablonu, GUID); dopasowanie encji `gCEnclave_PS` do miasta po
  nazwie; `GetCurrentTarget` postaci tylko gracz albo nikt (walki NPC między sobą skrypt widzi jako brak celu);
  `LastFightAgainstPlayer` bez Cancel (3) i Friendly (5) z `ZS_Attack_End`. Bez `Script_Game.dll` – nasze przybliżenie
  (wróg portu 4, reszta 2).
- **[zgad]** Boss = `gENPCType` 2 + miasto postaci (zamiast enklawy).
- **[zgad]** Nieprzytomny ma 1 punkt życia (w porcie 0 = martwy; w grze 0).
- **[zgad]** Po śmierci bohatera po 6 s otwiera się wybór zapisu – jak robi to oryginał, nie odczytano.
- **[nasze]** Napad na Ardeę: Hamlar (i towarzysze) walczą z orkami z przepisu portu (`defender`, `militia`); w grze
  wysyłają ich skrypty. Cel wybierają już według `FUN_1000a070` (Fix 1150), bez przydziałów z Fix 450.
- **[zgad]** Fix 878: poza użytkownika jak w `DetectFinalTargetAsOffset`. Nieodczytane są: stała obrotu
  `DAT_10308578` (przyjęto pół obrotu), numeracja `gEDirection` (4 = prawo) i wybór jednej z kilku póz (port bierze
  pierwszą; silnik – najbliższą w strefie nawigacji). Kowadła i inne stanowiska (`Cell::anvils`) nie mają jeszcze
  zapisanej pozy.
- **[do sprawdzenia]** Fix 874/883/1150: strefy SI Reddock. Logi z 12.12 są sprzed Fix 883 (brak linii
  `cell …: AI zones`), więc nie wiadomo, czy komórki świata je mają. Fix 1155 szuka właściciela także wśród encji samej
  komórki i nazywa w logu strefy bez znalezionego właściciela (`… owner GUID … not found …`). Potrzebny nowy log z
  wejścia do Reddock.
- **[nasze]** Pierwsze trafienie pokojowego człowieka przez bohatera zgłasza `Attack` bez sprawdzania zasłonięcia.

## Walka – wartości zgadywane (`src/combat/data.h`, `Tuning`)

- **[zgad]** Powrót wytrzymałości (opóźnienie 0,8 s, ¼ przy paradzie, ×1,6 w spoczynku); odległość odskoku 150 cm,
  gdy ruch nie niesie (koszty parady i odskoku, okno parady 0,5 s – odczytane, Fix 633–634).
- **[zgad]** Klasyczna SI (`AIMode` wyłączone): NPC trzyma paradę 0,35 s ponad czas, po którym zaczyna ona trzymać (0,5 s), i
  podnosi ją, gdy widzi nadchodzący cios. Rozszerzona SI trzyma paradę jak `ZS_Attack_Parade` (Fix 767).
- **[brak]** Własne ruchy `HeavyParadeStumble`, `ParadeStumbleR`, `SitKnockDown_GetUpAttack` / `_GetUpParade` (port
  gra zachwianie z boku ciosu, `ParadeStumbleL` i zwykłe wstawanie); pozy P1–P3 (port stoi w P0, `HitDirection`
  zwykłego ciosu zawsze 1);
  akrobatyczne uniki `ZS_Evade*`; bajt opcji +0x1eb (parada po 0,3 s, efekty zderzenia, faza `Recover` reakcji).
- **[zgad]** „Odczucie walki” (Fix 410): zatrzymania przy trafieniu, odrzut żywych (`livingHitImpulse`, oryginał
  tego nie ma – Fix 490 na życzenie gracza), wygięcie kości przy trafieniu (`bone_hits.h`), impuls do lalki.
- **[zgad]** Kształt tarczy (kula), długość ostrza z siatki (przybliżenie, nie kształt PhysX), masa ciała bez
  `TotalMass` z objętości kapsuły.
- **[zgad]** Ruch odskoku wybierany po słowie w nazwie; prędkość chodu w paradzie bez ruchu 160 cm/s.
- **[zgad]** Bieg w walce 450 cm/s (ludzie, orkowie), 500 (zwierzęta); kolejka atakujących (nasze, dla czytelności –
  w grze biją wszyscy).
- **[zgad]** Bez wytrzymałości (poniżej 1) brak ciosu (`minStaminaToAct`) – `_AI_Attack` tego nie sprawdza; czy
  sprawdza to sterowanie gracza w silniku, nie odczytano.
- **[brak]** Numery slotów `gESlot` przyjęte po kolejności nazw w Game.dll (1 RightHand … 9 Armor); port zakłada
  przedmiot ze slotu po jego rodzaju (pancerz, tarcza, broń), nie po numerze slotu.
- **[częściowo]** Szybkość ruchów walki z `0x100042a0`: od Fix 885 chory NPC ×0,75 i Arena na trudnym ×1,25 działają w walce wręcz; od Fix 995 także ruchy dystansowe NPC (strzał, napinanie kuszy ×1,5) i rzucanie czarów (`rules::rangedMoveSpeed`). W trybie
  alternatywnym kara za wytrzymałość liczona jako stosunek (baza+kara)/baza – nasze odczytanie.
- **[zgad]** Odmowa założenia przedmiotu bez wymagań (Fix 539): komunikat `HUD_MissingAttrib` i „DoesntWork” jak w
  skryptach; czy silnik (`gCInventory_PS::CanEquip`) pokazuje ten sam – nieodczytane. `DamageHitMultiplier` z
  szablonu tylko w logu (silnik może go ustawiać przy każdym ciosie).
- **[zgad]** Ochrona własna bohatera (`PROT_*`) dodawana do ochrony pancerza – nasze odczytanie (start: 0, Fix 533).
- **[brak]** Nienauczone stosy umiejętności (wszystkie czary i perki z `InventoryAssureStartupItems`) – port liczy tylko
  nauczone; jakość pochodni (8) i slot 6 Orkowej zguby (port zakłada ją jako broń) bez znaczenia w porcie.
- **[nasze]** Kamera (Fix 535–536): wiązka 9 promieni, zapas 25 cm; rośliny i płoty przy kamerze wycinane rastrem
  (60–170 cm). Kamery gry (`gCCameraAI`?) nie odczytano.

## SI i rutyny

- **[brak]** Z `NavigationMap.xnav` nieużywane: strefa przedmiotów użytkowych (3e), nakładające się koła (3c).
  Użyte od Fix 1139–1143: siatka (1, `GetZone`), klastry (`CanGoto`), PrefPath (uproszczone), ujścia ścieżek (3d).
- **[częściowo]** Strefy nawigacji z GUID są czytane tylko z plików `navzone` / `navpath` / `_nav_`; `.xnav` zna ich
  więcej (log `navareas … N of its M zones`). Punkt poza znanymi strefami: `CanGoto` wraca do własnego szukania drogi.
- **[zgad]** Fix 1139: domyślne `TopToleranz` / `BottomToleranz` (gdy plik ich nie ma) = 400 cm (`DAT_103080fc`,
  `DAT_102baea0` nieodczytane); flagi `LinkInner*` pominięte. Fix 1142: wybór PrefPath i wejście w nią uproszczone
  (stałe `DAT_10308118/20/28/40/48`, `DAT_10308340` nieodczytane). Fix 1143: rzut na brzegi ujścia ograniczony do
  0,1–0,9 (zgadywane).
- **[zgad]** Graf dróg z `.xnav` (Fix 514): węzeł połączenia przyczepiany do najbliższego punktu ścieżki z plików
  `.node` (do 10 m) – nasze, bo port nie zna GUID-ów ścieżek z `.node`; droga powrotna idzie wzdłuż punktów
  ścieżki, prosto tylko gdy koniec nie znalazł ścieżki. Wejście w graf: połączenia w strefie, w której stoi NPC, i
  6 najbliższych punktów w 40 m (nasze; gra szuka strefy przez `GetZone`).
- **[nasze]** Bez `.xnav` stare łączenie końców ścieżek (8 m, końce w jednej strefie) – tylko zapas; gra zawsze ma `.xnav`.
- **[nasze]** Gdy omijanie NegZones / kół przeszkód nie pozwala dojść do celu, droga jest liczona drugi raz bez nich
  (Fix 516). Gra tego nie robi (`FindWay` bez drogi → status 10), ale jej postacie idą przez strefę omijaniem, nie siatką
  portu. Od Fix 1140 bez drugiego liczenia, gdy strefy startu i celu leżą w różnych sieciach (status 9).
- **[zgad]** Kolizja ze świata to trójkąty modeli, nie kształty gry: `eCCollisionShape_PS` z gotowymi siatkami
  `.xnvmsh` (`_compiledPhysic.pak`) nie jest czytane. Części z maską alfa liczą się do kolizji tylko u encji z
  kształtem kolizji (Fix 515) – które z nich gra naprawdę blokuje, nie wiadomo.
- **[zgad]** Tolerancja wysokości NegZone / kół w `blocked`: od Fix 1139 pasmo wysokości ich strefy; ± 4 m zostaje
  tylko dla NegZone / koła ze strefy, której port nie czyta.

- **[zgad]** Rutyny dnia (`World::planDay`): tabela godzin 0–6 sen, 6–20 praca, 20–24 odpoczynek; jednostka czasu
  czekania (2160 jako sekundy gry) zgadywana.
- **[częściowo]** Kotwice (`gCAnchor_PS`): `gCInteraction_PS.AnchorPoint` grupuje punkty interakcji rutyny i
  `HaveABreak` rozpoznaje cel z kotwicą. Nadal brak wyboru punktu docelowego kotwicy, `UserCount`/`MaxUsers`,
  wędrówki (typ 1) i patrolu (typ 2); dane gry są rzadkie.
- **[brak]** Rutyny zwierząt: tabela godzin jest (`World::routineTime`, Fix 628), ale zwierzęta nie przechodzą przez
  `planDay` (brak ich punktów). Pełne wiązanie punktów według `RoutineNames`.
- **[zgad]** Narzędzia pracy (Fix 626): siekiera drwala w prawej ręce (gra daje ją przez `_AI_HoldInventoryItems`,
  slot nieodczytany); położenie przedmiotu w slocie bez przesunięć z szablonu. `ZS_Break` i `_AI_Enjoy` – Fix 820–827.
- **[brak]** Pełne stany i animacje `CurrentTask` dla postaci z mniej niż dwoma punktami.
- **[zgad]** Fix 1087: `ZS_HealSelf` po walce (`ContinueRoutine`, życie ≤ 60 %) leczy od razu, bez ruchu rzucania
  `It_Spell_Healing` ani picia mikstury; członek drużyny bez mikstury i nie klasy 1 / 2 – nic (co robi `_AI_UseItem` bez
  przedmiotu, nieodczytane). `ZS_HealSelf_Cast` (0x100a6cb0: przy `FUN_10003240` = 3, czyli konfiguracji broni 6 =
  magia po `_AI_HoldItems It_Spell_Healing`; cel = ona sama, `GetCastAction`, 0x2d tylko w 20 % jako PowerCast, `_AI_Cast`,
  potem `ContinueRoutine`) – leczenie jest, ruchu rzucania NPC poza walką port nie gra.

## Skrypty gry w interpreterze: przestępstwa, kradzież, walka (Fix 558–562)

- **[zgad]** `IsFreeLOS`: postać 180 cm wysokości, oczy 135 cm nad stopami (gra: ¾ wysokości pudła modelu, pudeł nie
  czytamy); promień zatrzymuje tylko statyczny świat (gra: też postacie i rzeczy ruchome).
- **[zgad]** `GetZone` zna tylko pokoje z właścicielem; inne strefy nawigacji skrypty widzą jako brak (wtedy liczy się
  linia wzroku). Wysokość pokoju ± 250 cm od średniej wierzchołków.
- **[zgad]** Które zestawy właściwości ma postać gry: 14, 21, Damage, EventFilter, 108 zostawione włączone.
- **[zgad]** `CombatState` = 1 dla walczących z bohaterem.
- **[brak]** Pokój, którego właściciela (GUID) nie znaleźliśmy w plikach miasta, jest pomijany – tam nikt nie widzi
  kradzieży. Log `owned rooms of …` podaje, ilu właścicieli nazwano.
<!-- coderabbit-ai-generated:v1 -->

<!-- coderabbit-ai-generated-section:v1:6557de35167cb518b587ee8b316376b304bc54129957758378ac303ee8cfe426 -->

- **[brak]** `FinishingAttack` (`Action` 15), `LastFightAgainstPlayer`, efekty stanu
  (`HasStatusEffects`) i jakość przedmiotu (`GetQuality`). `IsDropped` rozpoznaje przedmioty upuszczone przez NPC,
  także po wczytaniu zapisu; pozostałe źródła upuszczania nie są jeszcze obsługiwane.

<!-- /coderabbit-ai-generated:v1 -->
- `AddEnclaveTheftCount` (0x10060930) liczy kradzież przy podniesieniu przedmiotu (`PS_Normal_Take`) i przy zamknięciu
  skrzyni (`PS_Interact_Chest_Loop`) według DLL, bez świadków (Fix 836). **[brak]** Wywołania z innych skryptów
  (interpreter DLL) są tylko w logu (`SetPoliticalPlayerCrime` działa od Fix 842).
- **[zgad]** Fix 1154: komunikat `gCInfo_PS::Give` – łącznik między liczbą a nazwą przedmiotu („N x ”) i kolejność
  przy złocie („N ” + `GO_GoldTaken`) nieczytelne w dekompilacji. **[brak]** Postać przemieniona (`IsTransformed`) –
  inna gałąź `GetTheft` pominięta.
- **[zgad]** `gCSVMManager::GetStringID` zwraca sam klucz (używa go tylko `_AI_Say`); `FormatSampleName` składa
  `SVM_<głos>_<klucz>`. Ruch ust kwestii SVM port bierze z `.xlip` o nazwie pliku dźwięku (Fix 663); samo
  `StartFacialAni` silnika (mimika poza ustami) pomijane.
- **[zgad]** Powód ataku w walce, którą port zaczyna sam: 9 `ReactToDamage`, gdy cel atakuje tę postać (albo
  bohater ją uderzył), inaczej 12 `Enemy` (gra ustawia go w `AssessHit` / `AssessTarget` – tych port nie woła).
  Okrzyk raz na 3 s na postać (nasze), dalej przerwa 0x1000bc20 z DLL.
- **[brak]** `ZS_Flee`: punkty ucieczki z nawigacji (`GetNearestFleePoint`, `gCNavigationMap`) i punkty `Roam`
  (`UseType` 109) nieczytane – ucieka tylko do innych ludzi. Kandydaci: postacie wczytane do 5000 cm (nasze:
  zasięgu `GetEntities` nie odczytano). `ZS_Flee_GoBack` biegnie prosto od napastnika (cel `_AI_Goto_Ext`
  nieodczytany), 400 cm/s jak towarzysze. Koniec `ObserveFollower` po 30 s z napastnikiem daleko, poza zasięgiem
  bohatera albo gdy napastnik leży (nasze – w DLL stan trwa). `RunAway` raz na 5 s na postać (nasze; rodzaje przerw
  0x1000bc20 nieodczytane). Uciekają tylko ci, którym skrypty dały `ZS_Flee` (świadkowie kradzieży i morderstwa);
  zwierzęta (`IsAmbientCreature`, `CanAttack` 0x10057ce0) po ciosie nie uciekają.
- **[brak]** `GetProtection` z DLL – gałąź
  zrównoważenia alternatywnego czyta obiekt zbroi silnika wprost; zostaje `rules::heroProtection`. Reszta
  `AssessHit` z DLL (zatrzymanie w kodzie CRT 0x100bee3a).
- **[brak]** Dobijanie (`HasAttackReasonToKill` → `_AI_FinishingAttack`): na razie tylko log przy ogłuszeniu.
- **[zgad]** Powód ataku postaci znany tylko, gdy ustawiły go skrypty z DLL; wrogowie portu (bandyci, potwory) mają
  0 None. Fokus bohatera dla `AssessMurder`: postać, z którą może mówić / ciało do przeszukania.
- **[nasze]** Bez DLL morderstwo liczy się tylko przy zabiciu pokojowej osoby (świadkowie do 15 m, jak inne
  przestępstwa).

## Pokoje z właścicielem, spanie, polecenia rozmów (Fix 610–613)

- **[zgad]** `InfoWait`: `ID1` w milisekundach (licznik jednostki skryptu rośnie o czas klatki × stałą Game.dll
  0x10308038, nieodczytaną). Log `info …: InfoWait N` – porównać długość pauzy z PC.
- **[brak]** Polecenia rozmów jeszcze bez wersji portu (odczytane, `docs/walka.md`): `Wear`,
  `FullStop`, `Humanize`, `Excuse` / `Bribe` / `SayGuardNews` / `SayBossNews` (polecenia SI `_AI_*`),
  `DecreaseRevolCount` (`PoliticalCrimeCount`), `Spawn`, `MoveTo`, `Set*Point`. `ShowPicture` tylko z obrazów `g3.igl`
  (inne nazwy – log `not in g3.igl`). `Use` postaci i `SaySound` bez ruchu. `SetSlavery/Mob/PartyEnabled` i `SetClass`
  tylko zapamiętane (warunki rozmów, które je czytają, jeszcze nie).
- **[zgad]** Kto widzi bohatera w pokoju (`zonesUpdate`): żywe, spokojne postacie do 1500 cm, ±400 cm w pionie, z wolną
  linią – zasięgów percepcji silnika nie odczytano; co 0,5 s.
- **[zgad]** `GetDirectionTo`: wektor w układzie świata (y w górę); układ gry nieodczytany. `PlayerFame` miasta =
  reputacja `ModReputEnc` o jego nazwie. `GetPoliticalFame` od Fix 680 czyta sławę stronnictwa trzymaną przez port.
- **[częściowo] Fix 1002** `ZS_ObserveSuspect` (0x1001e570): siedząca/leżąca/klęcząca postać (AniState 6–9), która ma
  bohatera w polu widzenia (`IsInFOV`), zostaje na miejscu i po końcu obserwacji wraca do tego, co robiła. **[zgad]**
  pole widzenia = półprzestrzeń przed postacią (kąt `IsInFOV` nieodczytany). **[brak]** obrót głowy
  (`SetLookAtTarget`) – port nie ma patrzenia głową dla postaci. `ZS_ReactToZone`: `_AI_SelectWeapon` (broń w ręku) nie pokazany;
  okrzyk `FUN_1000baf0` gra zawsze (warunek nieodczytany).
- **[zgad]** Spanie (Fix 615): właściciel rozmów łóżka = nazwa modelu (sprawdzić z `story: infos with Sleep by owner`);
  ruchy łóżka wybierane po nazwach (`hero bed motions`), miejsce = początek obiektu łóżka, kierunek = jego oś z (jak
  ławki); ściemnienie ekranu nasze; odłożenie pochodni nie grane; nazwy `FO_Bed` / `FO_SleepGround` zgadywane (inaczej
  „Łóżko” / „Posłanie”). Łóżko zajęte przez postać nie jest sprawdzane.
- **[gra]** Reakcja na pokój: `GetZoneAttitudeToPlayer` (0x1000f410) daje 1 (przyjazny) dla pokoju, którego właścicielem
  jest osoba, a nie miasto (właściciel bez `PSEnclave`) – wtedy `AssessPlayerZone` i `AssessPlayerEnterZone` nic nie
  robią. Reagują tylko pokoje miast. W domach osób działa ocena kradzieży (`IsBotheredByPlayerTheftOf`).

## Zadania (Fix 619, `docs/zadania.md`)

- **[brak, dane]** `gCQuest_PS::CheckDeliveryEntitiesStatus` (Game 0x10156bb0): z dekompilacji wynika tylko, że tablica
  skoków ma **dwa** adresy (0x10156c50, 0x10156c54; tuż za nimi bajty indeksów 0x10156c58 dla typów 0–13), czyli są
  tylko dwie gałęzie (zapewne „sprawdź liczniki i zakończ” oraz „nic”). Który typ idzie do której – potrzebne surowe
  bajty `Game.dll` (0x10156bb0–0x10156c70), których nie ma w scratchpadzie. **[zgad]** Port: liczniki pełne →
  `G3A_Goal_<zadanie>` (otwiera rozmowę Delivery), a zadanie bez takiej rozmowy kończy `checkDeliveryStatus`.
- **[brak]** Liczniki `OnNPCDefeated` (typ 3 poza areną) i `OnReceiveItem`. (`OnNPCKilled`: Fix 1136, `OnSpellCast`: Fix 1137,
  `OnEnter`: Fix 851, `OnEnclaveStateChanged`: Fix 700.)
- **[zgad]** Fix 1137: `OnSpellCast` porównuje `SpellName` z nazwą szablonu czaru bez wielkości liter (bCString::Compare
  nieodczytany); tylko czary bohatera z celem-postacią. Log `quest: gCQuestManager_PS::OnSpellCast`.
- **[zgad]** Fix 1135: `PERM_NEWS` ustawiany przy każdej rozmowie (w grze w `ZS_Talk` gracza – czy ten stan biegnie też,
  gdy rozmowę zaczyna postać, nieodczytane).
- **[gra] martwe zdarzenia gry** (Fix 1138): zdarzenia z `ConditionPlayerKnows`, których nie ustawia żadna rozmowa ani
  skrypt `Script_Game.dll` / `Game.dll` (brak ich nazw w dekompilacji): `BUG`, `BUGGY`, `Hoshi_Raus`, `Hohi_Raus`,
  `Raus_Info`, `PARANOIA`, `ForSave`, `ROLESWITCH`, `sh_DeadInfoFile`, `Nogame_Outro`, `NoGameInfo`, `NoGameInfo_Outro`,
  `dasistueberfluessig`, `Xardas_DiesesEndeIstUeberfluessig`, `Russel_MAULKORB_UBERFLUESSIGEINFO`,
  `OvertimeImArsch_BugFix`, `Olivier_Test` – nazwy testowe i „überflüssig”, w grze martwe. Bez źródła w DLL także:
  `Xardas_Supply`, `Tippler_Tapdancer`, `Tippler_Price`, `Leif_NoFriend`, `LardoQuest`, `Denpok_GetMeatFromGambal`,
  `Alter_Mist_Mattes` – **[dane]** mogą być `UseFunc` rzeczy świata (spis komórek: linia raportu
  `story: game events set outside the infos`), inaczej też martwe. `PultBenutzt`, `ChestOpen`, `AnvilUsed`,
  `GrindstoneUsed` to najpewniej `UseFunc` pulpitu, skrzyni, kowadła, kamienia szlifierskiego – raport policzy je po
  wczytaniu ich komórek.
- **[zgadywane, Fix 624]** Arena: obszar areny = strefa nawigacji o nazwie `DestinationEntity` albo strefa, w której
  stoi encja o tej nazwie; bez strefy 1000 cm wokół (zgadnięte). Porażka bohatera (`OnNPCDefeated` → Lost) i śmierć
  przeciwnika (`OnNPCKilled` → Failed) od Fix 689. Stan areny po wczytaniu zapisu – jeszcze nie. `gCArena_PS::Status`
  (ustawiany przez silnik) port zastępuje własnym sprawdzaniem obszaru.
- **[zgad]** Nazwy w nagrodach: `PoliticalSuccess` / `EnclaveSuccess` jako klucze reputacji portu (te same co
  `ModReputPol` / `ModReputEnc`?), `AttribSuccess` przez `attribByTag` (inne nazwy → `NOT MAPPED` w logu).
- **[zgad]** Report / DriveAway: oddanie kończy zadanie od razu (w grze licznik + `CheckDeliveryEntitiesStatus`).

## Skrzynie – podejście (Fix 571)

- **[nasze]** Bohater „jest na miejscu” w promieniu 8 cm; po 5 s (zablokowany) otwiera tam, gdzie stoi; obrót w
  miejscu 2,5 rad/s jak przy obracaniu za kamerą. Jak gra prowadzi gracza do `OffsetPose` (prędkość, bieg czy chód,
  tolerancja) – nieodczytane. `AniDirection` tylko w logu. Inne obiekty (kowadło, pulpit, posąg) dalej bez podejścia.
- **[zgad]** Kierunek obrotu kwaternionu `OffsetPose` wybierany według tego, który patrzy na skrzynię.

## Pulpity (Fix 650–651)

- **[brak]** Losowanie `NothingNew_00..02` – generator portu (gra: własny `Random`, nieodczytany); przyrost atrybutu
  w toaście (`PrintAddValue` gry ma swój wygląd – nieodczytany). Nazwa `FO_Bookstand` zgadnięta.
- **[brak]** Użycie pulpitu zapisywane po id z modelu i pozycji (nie GUID encji); `UsedByPlayer` z pliku tylko czytany.
- **[brak]** `BS_Chronicles`: `SetSectorStatus G3_Nordmar_01_Monastery_Chronicles_Story_01` – czy port ma osoby/obiekty
  w tym sektorze, nie sprawdzone.
- **[brak]** Skrypt przedmiotu (`gCItem_PS::ExecuteScript`, Game.dll 0x100b9df0: `SetGameEvent`, `RunQuest`,
  `AddQuestLog`, `ShowGameMessage`… przy użyciu przedmiotu) – port go nie czyta; listy mogą w grze ustawiać zdarzenia.

## Ochrona i statusy (Fix 652–657)

- **[brak]** Lód z pocisków (czary Ice ze ścieżką 3) i ogień z czarów oraz od broni NPC na bohatera
  (`Perk_ResistHeat`/`ResistCold`). Ogień ze strzał bohatera jest od Fix 660, z broni wręcz od Fix 656.
- **[brak]** Choroba (status 8): żadna broń nie ma jakości 0x2; drugi warunek `CanBeDiseased` (pole Entity +0x94
  zadającego) nieodczytany; skutki (regeneracja 1 zamiast 10, prędkość × `DAT_101075e0`) nie zrobione.
- **[częściowo]** `Script_Game.dll.c` potwierdza, że `FUN_1002d530` uruchamia `eff_magic_firespell_target_01`
  dla trafionego celu, a `FUN_10058fd0` wybiera `eff_magic_icespell_target_01..03`; `FUN_10059160` zatrzymuje
  efekt lodu i uruchamia odpowiadający mu `eff_magic_icespell_burst_01..03`. Nie potwierdza to jednak obsługi
  tych efektów przez port ani ich parametrów z szablonów VFX.
- **[dane]** Efekty statusowe nadal nie mają potwierdzonych czasów procesu (`−5 życia co sekundę` pozostaje
  zgadywaniem). Po udostępnieniu `Engine.dll` sprawdzić proces/status i wiązanie `gCEffectCommandSpawnEntity`
  (BoneName, CoordinateSystem, AutoKill, Offset); z danymi gry uruchomić
  `python tools/probki.py efekty "Library/g3.efm" "Templates/VFX/.*" --data <katalog-Data>` (albo z `--list`,
  by uzyskać nazwy) i `python tools/skan.py --data <katalog-Data> --only "(Library/g3.efm|Templates/VFX/)"`.
  Oczekiwane logi portu: `fx: effect …` z nazwą
  efektu oraz `fx: template …: particles …`; dla kości potrzebny jest dodatkowy jednorazowy log nazwy kości,
  CoordinateSystem i transformu w chwili uruchomienia. Bez DLL / szablonów nie ustalać czasu, offsetu ani trajektorii.
  Fix 903 dodał test parsera `gCEffectCommandSpawnEntity` i log efektu z nazwą kości, `CoordinateSystem`, zakresem
  `Offset` oraz GUID szablonu. Sama implementacja śledzenia kości nadal czeka na potwierdzony enum `gEEffectLink`
  i transform w `Engine.dll`.
- **[zgad]** Zamrożenie trzyma bieżącą pozę zachwiania (port zaczyna reakcję na cios przed `AssessHit`), gra zamiast
  zachwiania od razu `ZS_Freeze`. Po rozmrożeniu NPC wraca do walki (gra: `ZS_Smalltalk_Partner_Loop`).
- **[brak]** Alternatywny balans: połowa obrażeń w walce z powodem `Arena` (18) i mnożnik pocisków na trudnym poziomie –
  port nie ma powodu ataku Arena ani pocisków w walce.
- **[zgad]** Losowanie 1–2 % ciosu przy pełnej ochronie (alternatywny balans) – generator portu zamiast
  `Entity::GetRandomNumber(2)`.
- **[brak]** Hełmy: do `PROT_*` bohatera liczone są pancerz, tarcza i biżuteria; port nie ma osobnego slotu hełmu.
- **[zgad]** Karta postaci pokazuje liczbę z `GetProtectionForHUD` bez „%” – wygląd na PC do porównania.

## Interfejs i ustawienia

- **[zgad]** Fokus czaru bez namierzenia (Fix 1104): osoba najbliżej środka widoku według miary przycisku celu
  (`rangedLockScore`); fokus gry w `PS_Magic` (`PSFocus`, tryb kamery 2) nieodczytany.

- **[zgad]** Chód z runą (Fix 1077): bez ruchów `Hero_Stand_None_Cast_P0_Move_*` ręka z runą nałożona na chód bez broni
  (nasze); czy gra ma ten zestaw – sprawdzić linię logu `hero moving with a rune`.
- **[nasze]** Łupienie ciała (Fix 1078): broń chowana, przyklęknięcie, potem okno; kolejność i limit 3 s nasze.

- **[częściowo] Interfejs gry:** natywne strony portu blokują sterowanie i walkę podczas ekwipunku, mapy, dziennika
  i handlu; kategoria kupca oraz pojedynczy/hurtowy handel są obsługiwane. HUD aktualizuje paski z atrybutów bohatera,
  pokazuje celownik przy celowaniu, nazwę fokusu i pasek życia przeciwnika w walce. Komunikaty `PrintGameMessage`
  trafiają teraz do kolejki HUD (maks. 10, `DecayDelaySeconds=3`); zachowane kolory typów są z palety portu.
  Fix 953: `GUI2::Open<Page>`/`ClosePage` dla stron portu (inwentarz, umiejętności, czary, zadania, mapa, księga, list); niedowiązane: `OpenTrade`, `OpenLoot`, `OpenAlchemy`, `OpenSmithing`, `OpenCooking`, `OpenFry`, `OpenBless`, `OpenPoison`, `OpenSharpen`, `OpenDialog`, `ToggleQuickSlots`. Brakuje pełnej konfiguracji kanałów `log.ini` (w tym
  `Battle.L0–L2`) i `PSInfoManager::ChildMode`. `PlayerOpenMap` nadal otwiera stronę Dokumenty; zgodność z osobną
  stroną Map z gry wymaga potwierdzenia na zrzucie z PC.
- **[zgad]** Wybór poziomu trudności jest w menu Inne portu, nie w oknie trudności gry (nazwy już z
  `HUD_Difficulty_*`, Fix 541).
- **[zgad]** Trofea zwierząt (Fix 585): przedmiot z `TS_Trophy_*` tylko przy nauczonych `RequiredSkill1..2` – nasze
  odczytanie pól szablonu; kod silnika (rozkład `Trophy`) do sprawdzenia w `Game.dll`. Liczba trofeów (Min/Max
  stosów) jak przy innych zestawach.
- **[zgad]** Poziom walki bohatera (Fix 586) dla topora / 2H / halabardy (`Perk_Axe_*`) i kija (`Perk_Staff_*`) –
  grupy z `GetPlayerSkillDamageBonus`; w 0x1002afc0 nie sprawdzone. Dwie bronie 1H (`Perk_1H1H_*`) – brak.
- **[zgad]** `SayKeepItUp` (Fix 605, 607): okrzyk SVM `KeepItUp` nauczyciela – pliki są dla każdego głosu, ale że
  polecenie gra właśnie je (i bez napisu) – z nazwy polecenia; kod w `Game.dll` nieczytany. Usta poruszają się
  od Fix 663, według `.xlip`.
- **[nasze]** Okrzyki SVM bez napisów na ekranie (Fix 609, życzenie gracza) – czy gra na PC je podpisuje, nie
  sprawdzone.
- **[zgad]** Join/Dismiss (Fix 618): `Join` wymaga `PartyEnabled` (przesunięcie +0x29), skutek jak `JoinPlayerParty` –
  gałęzie `OnEndInfo` 14/15 do odczytu w `Game.dll`. `PartyEnabled` ustawione w plikach świata/szablonach (bez
  `SetPartyEnabled`) – nieczytane; polecenie konsoli `SetPartyEnabled` nadal od razu każe iść za bohaterem.
- **[nasze]** Przewijanie palcem listy wyborów w rozmowie (Fix 597) – zamiast kółka myszy z PC.
- **[zgad]** Lekcje nauki jako kwestie `PC_Hero` (Fix 591): menu, `Powrót`, powtarzalność lekcji atrybutów i powrót
  do góry w nowej rozmowie – nasze; sprawdzić w logu (`lessons …`) i na PC, jak wygląda lista nauki.
- **[zgad]** Okno umiejętności i księga (Fix 592–593): położenia siatek, nagłówków i opisu zmierzone na zrzutach z
  PC (`g3.gui.res` nie odczytany). Nienauczony perk: drugi obrazek ikony z `g3.igl` (`icon …: variants …` w logu), a bez niego
  ikona pod szarą zasłoną; brak ikon `Perk_1H1H_Se…` i `Perk_OrcHunter…` (przyczyna w `skill icon …`). Księga pokazuje tylko nauczone zaklęcia; miejsce księgi na stronie (środek) zgadywane.
  Puste pola siatek rysowane przez port – jeśli tło już je ma, będą ciemniejsze.
- **[zgad]** Strona Dokumenty (Fix 595): położenia zmierzone na zrzucie z PC; tło lewego widoku (ciemna szyba z ramką)
  i tło listy (tło ekwipunku) nasze, obraz księgi szukany w `g3.igl` po nazwie lub rozmiarze (ok. 594 × 501 na
  arkuszu 16). Listu, przepisu i mapy nie widziałem na PC – układ tekstu jak w księdze.
- **[zgad]** Dokumenty: mapa rysowana z `Bitmap` (obraz z `g3.igl` albo tekstura), a mapa świata bez obrazu –
  z `g3_hud_maps_03.dds` (wybór po nazwie przedmiotu, nasze). Mapy świata na stronie zadań (`PlayerOpenMap`) brak.
  `Header`/`LeftText`/`RightText` czytane jako indeks napisu (u16) – jeśli w logu puste, inny zapis
  `eCLocString` w szablonach.
- **[brak]** Strony umiejętności/zaklęć tylko pokazują – nauka nadal u nauczyciela; zaklęć nie da się stąd rzucić
  ani położyć na pasek.
- **[brak]** Limity atrybutów (`Cap=` w `skilladmin.txt`) przy nauce nie sprawdzane.

- **[zgad]** Fix 1095: księga zaklęć bez `Spell_template_*`, `Spell_teleport_*`, `Spell_transform_*` (nie porównane z PC);
  ikony czarów bez `Texture` w szablonie stosu dobierane po podobnej nazwie obrazka.
- **[nasze]** Fix 1093: okienko obecnych atrybutów przy nauce.

- **[nasze]** Fix 1112: bohater posadzony ciosem wstaje sam po 3 s (w DLL czeka na polecenie gracza).

- **[zgad]** Fix 1115: przedmioty sektora włączonego przez fabułę zostają w świecie po jego wyłączeniu (i po wczytaniu starszego zapisu w tej samej sesji).

- **[nasze]** Fix 1120: lektor dialogów (syntezator mowy telefonu); płeć głosu po nazwie głosu postaci `[zgad]`; okrzyki SVM
  i rozmowy NPC między sobą nie są czytane.
- **[zgad]** Fix 1119: separatory `;` na krawędziach tekstów tabeli napisów odcinane (podział kolumn w `eCLocAdmin::ReadUnicode`
  nieodczytany do końca).

- **[zgad]** Fix 1123: slajdy ekranu wczytywania losowane z `g3_hud_slides_00..43.dds` (gui.pak; lista plików gracza: dokładnie
  te 44, innych `hud_slide` nie ma), arkusze miniatur pomijane po czarnej prawej części.
- **[zgad]** Fix 1124/1125: progi pustego nagrania (0,3 s, 1500 B/s, plik < 5200 B) i arkusza miniatur (85 % czerni po prawej). Gra wylicza `G3_HUD_Slide_%02d.tga` od 00 do pierwszego brakującego (Game.dll 0x1008ef0b, strona
  `HUD_Page_Slideshow`) – czy ekran wczytywania bierze te same, nieodczytane.

## Wydajność i grzanie (Fix 524–526, nasze)

- **[nasze]** Odległości rysowania (Fix 1057, porównanie w `docs/plan_rysowania_swiata.md` pkt 8): gra – szczegółowe
  obiekty do `DistanceHigh.fFarClippingPlane` 6000 / 8000 / 10000 cm, świat niskiej szczegółowości do
  `DistanceLow` 25000 / 50000 / 100000 cm; port – szczegółowe komórki do 300 / 450 / 600 m, horyzont od 200 m.
- **[zgad]** Fix 1071: `VisualLoDFactor` / `ObjectCullFactor` encji (eCEntity +0x128 / +0x12c) i kontekstu (eCContextBase +0x48 /
  +0x4c) = 1,0 (wartości domyślne); dane encji z plików świata nieczytane. Które encje silnik odcina po zasięgu (flagi
  0x8000000 / 0x10000000) zamiast po wielkości – nieustalone: port odcina po wielkości tylko statyczne obiekty komórek.
  `ObjectDetails.fRangedBaseLoDOffset`, `fLowPolyObjectDistanceCulling`, `enuMeshLoDQualityStage` nieużyte. Zanikanie
  obiektów (alfa w paśmie 0,6–1,0 T) rysowane w całości `[nasze]`. Własne ustawienia (profil „własna”): ObjectDetails z
  odległości widzenia `[nasze]`.
- **[brak]** Głębia ostrości (`DepthOfField`, `Render.DOFStart` / `DOFEnd`), `Noise`, `Feedback`, `Antialiasing`,
  `LensFlare`, `ColorGrading` opcji gry; `ShadowQuality` 1–4 – poziomy silnika nieodczytane (port: 1024 / 2048).

- **[brak]** (Fix 1056) Zanikanie roślin: gra losuje `FadeOutStart` = zasięg × 0,65–0,75 (0x1005a260, stałe 0x10488730,
  0x105ef9ac) i rozpuszcza je alfą (`XFX_VEGETATION_ALPHADISOLVE…` w `ge_vegetation.fx`) – port ucina na granicy zasięgu.
  **[zgad]** Kolejność kęp przy przerzedzaniu: gra sortuje wpisy węzła siatki 1000 cm (`SortCompareEntry`), port numeruje
  w kolejności wczytania w komórce.

- **[nasze]** (Fix 1053) Instancing komórek świata: obraz powinien być identyczny jak wcześniej – do porównania
  zrzutami przed/po (Ardea, start gry; wybrzeże ok. 86134,14216). Pozycja wierzchołka liczona `viewProj · (model · p)`
  na karcie zamiast `(model·viewProj)` z CPU – możliwe drobne różnice głębi (migotanie nakładających się części);
  woda jeszcze bez instancingu; cienie instancyjne od Fix 1054.
- **[nasze]** (Fix 1055) Uproszczenie drzew na odległość: co rysuje niższy poziom (pień + konary + ½ kart, pień + ¼
  kart) – nasze, bo port buduje drzewa sam zamiast SpeedTree. Wzór przejścia z `Engine.dll` (0x102c5b80), granice z
  bloku LoD `.spt` (9002/9003) – **które z tokenów to bliska i daleka granica, nieodczytane**: brana mniejsza i
  większa wartość, gdy obie wyglądają na odległość (≥ 100 cm); inaczej nasze 6000/20000 cm. Log `tree LoD …` pokaże
  wartości z plików.
- **[nasze]** (Fix 1052) Obiekty za małe, by je było widać (promień poniżej 0,3% / 0,2% / 0,12% odległości przy zasięgu niskim / średnim / wysokim, ok. 3 / 2 / 1,3 px), nie są rysowane. Progi dobrane przez nas, nie z gry.
- **[nasze]** (Fix 1051) Opcja testowa „Test - sam świat” (Wydajność): postacie nierysowane, bez logiki postaci, skryptów, straży i walki. Nie zapisywana; tylko do pomiaru, ile kosztuje sam świat.
- **[nasze]** (Fix 1049) Postacie dalej niż 80 m (2× Entity.ROI) aktualizowane co 16. klatkę zamiast co 4. Poza zasięgiem
  i tak są stawiane od razu u celu, a stworzenia nic nie robią. Dane bohatera do walki (ochrona, perki) liczone
  ponownie tylko przy zmianie ekwipunku, torby lub wiedzy, i co sekundę.
- **[nasze]** (Fix 1048) Wskazówki wydajności Androida (`APerformanceHint`, Android 13+): sesja z głównym wątkiem
  i wątkami roboczymi, cel = czas klatki z limitu (bez limitu 120 Hz), co klatkę zgłaszany czas pracy. System podnosi
  taktowanie rdzeni, gdy klatka nie mieści się w celu. Wpływu na grzanie jeszcze nie mierzono.
- **[nasze]** (Fix 1047) „Rozdzielczość 3D” (Opcje → Wydajność; 100 / 85 / 70 / 55%): obraz 3D rysowany w mniejszej
  rozdzielczości i rozciągany na ekran, HUD w pełnej. Profile jakości: niska 70%, średnia 85%, wysoka i bardzo wysoka 100%.
- **[nasze]** (Fix 1046) „Odległość widzenia” ustala też, jak często pozowane są dalsze postacie w polu widzenia:
  wysoka – od 12 / 20 m co 2. / 3. klatkę; średnia – od 8 / 15 / 25 m co 2. / 3. / 4.; niska – od 6 / 12 / 20 m.
- **[nasze]** (Fix 1041) Wątki robocze (rdzenie − 2, najwyżej 3) liczą pozę i skórowanie postaci; zderzenia, ragdoll,
  drgnięcia, broń w rękach, wysyłka siatek i cała logika SI zostają na głównym wątku. Wątki nie są przypięte do rdzeni.
  Wyłącznik: Opcje → Wydajność → „Wielowątkowość postaci” (Fix 1047: przeniesione z Grafiki). Rysowanie świata (Vulkan, Tempest) dalej na jednym wątku.
- **[nasze]** (Fix 1040) Testy podłoża: promień pionowy liczony osobną drogą (kwadrat trójkąta z góry, potem wysokość
  płaszczyzny – ten sam wynik co Möller–Trumbore, sprawdzony na 200 tys. losowych trójkątów). `groundHeight` pamięta
  1024 ostatnie odpowiedzi po dokładnym (x, z, yMax), czyszczone przy każdej przebudowie siatki zderzeń.
- **[nasze]** (Fix 1038) Animacja postaci w polu widzenia: poza 12 m poza i skórowanie co drugą klatkę, poza 20 m co
  trzecią (wcześniej poza 20 m co drugą). Gra animuje na GPU i takiego ograniczenia nie ma. Wpływy kości upakowane do
  początku tablicy (`Influence::pack`) – to samo skórowanie, tylko bez przeglądania pustych 17 miejsc.

- **[nasze]** Mapa cieni rysowana co drugą klatkę (między nimi zostaje stara z jej macierzą) – cienie ruchomych
  postaci odświeżają się ~20 razy na sekundę.
- **[nasze]** Postać poza widokiem (z zapasem 7 m) nie jest pozowana ani skinowana; dalej niż 20 m – co drugą klatkę.
- **[brak]** Skinowanie postaci wciąż na CPU (gra robi to na GPU) i osobne wywołanie rysowania na każdą część
  modelu (do 7000 na klatkę w miastach) – instancjonowanie jeszcze nie zrobione.
- **[brak]** Kolizja w miastach do 900 tys. trójkątów (`collision_tris`) – do sprawdzenia, czy promień jej budowy
  nie jest za duży.

- **[brak]** Grupy `NoMip=true` w `imagequality.ini` (`_Intern`, `Startscreen`, `__GUI_*`): w DLL flaga jest zapisywana odwrotnie
  (wartość `false` daje 1), więc `Min` może przycinać także takie obrazy; port zostawia je w całości (nie sprawdzone).

## Źródła zewnętrzne (do sprawdzania faktów)

- `georgeto/gothic3sdk` (GPL-3.0): nagłówki klas z eksportów DLL z offsetami pól (`GE_ASSERT_PROPERTY`), np.
  `g3/Engine/include/g3sdk/Engine/ge_precipitation_ps.h`, `ge_weatheradmin.h`, `ge_weatherzone_ps.h`; wyliczenia
  `EngineEnum.h`. Offsety `eCPrecipitation_PS` zgadzają się z naszym odczytem z Ghidry.
- `georgeto/g3dit` (GPL-3.0, Java): czytniki `.lrentdat`/`.node`/`.secdat` (`LrentNode`), nawigacji `.xnav`
  (`NavMap`: NavZone, NegZone, NavPath, PrefPath), opisy właściwości wszystkich klas (`classes/desc/CD.java`), wyliczenia
  (`enums/G3Enums.java`). Według niego czytamy już `.xnav` (Fix 513).
- Licencja GPL-3.0: kodu nie kopiujemy (port musiałby przejść na GPL), bierzemy tylko fakty (nazwy, układy pól,
  formaty) i sprawdzamy je w DLL i `.pak`.

## Łuk i kusza (Fix 658–661)

- **[zgad]** Grawitacja lotu 981 cm/s² (scena PhysX gry nieodczytana); tłumienie 0,01 z gry. Lot najwyżej 10 s (nasze).
- **[zgad]** Strzała wbita w świat zostaje 60 s (gra: 60000 ms dla przyczepienia do ciała; dla świata nieodczytane).
  W ciele postaci trzyma się w układzie jej korzenia (gra: na kości), najwyżej 8, nie w głowie.
- **[zgad]** Głowa (×2) = górne 15 % wysokości człekokształtnego; gra pyta, czy trafiona kość ma w nazwie `_Head`.
- **[zgad]** Ciało postaci przy trafieniu = pionowy walec (promień `personRadius`, 180 cm osoba, 160 × skala stwór).
- **[zgad]** Reakcja trafionego jak na zwykły cios (`Action::Attack`); `OnHit` dostaje akcję strzelającego – dla pocisku
  nieodczytane. Mnożnik ×2 przy `FUN_10007250 == 2` w `AssessHit` – nieodczytane, czego dotyczy; nie zrobione.
- **[zgad]** Start pocisku: ręka z amunicją + kierunek celowania × 100 cm (gra: poza przedmiotu − jego oś Z × 100;
  osie przedmiotu w szkielecie portu nieznane). Model strzały obrócony osią Z wzdłuż lotu (oś modelu nieodczytana).
- **[zgad]** Rozmiar celownika: `SetCrossHairSize` (1 blisko, 0 daleko) skaluje okno między dwoma rozmiarami zasobu GUI,
  nieodczytanymi – port: od połowy do całego rozmiaru obrazka `g3_hud_crossshair` (przy 768 liniach).
- **[zgad]** Mieszanie póz celowania Fwd/Up/Down liniowo wg kąta `dot(góra, kierunek)`; przenikanie nakładek 0,1 s.
- **[zgad]** Kusza po strzale przeładowuje się sama (gra: `PS_Ranged_Walk` czeka na akcję 0x27/0x2a – kto ją wysyła po
  strzale, nieodczytane). Po napięciu kusza od razu wraca do celowania (`PS_Ranged_Reload` → `PS_Ranged_Aim`, z gry).
- **[zgad]** Puszczenie przycisku w trakcie `Raise` (łuk jeszcze podnoszony) strzela zaraz po wejściu w naciąg – gra w
  `PS_Ranged_Aim` akcji nie sprawdza. Naciąg liczony od początku `PS_Ranged_PowerAim` także w `Aim_Loop` (lokalny
  callback `OnPowerAim_Loop`; czy `GetStateTime` zeruje się przy zmianie stanu – nieodczytane).
- **[zgad]** Przeładowanie kuszy: po `Cock_Begin` (z szybkością perków) port gra jeszcze `Reload_Begin/_End` – które
  ruchy gra `_AI_HoldInventoryItems`, nieodczytane. Łuk: `Reload_Begin` (bez strzały) + `Reload_End` (ze strzałą).
- **[nasze]** Punkt celowania szukany od miejsca promienia kamery obok bohatera, najdalej 200 m; trafiony daleko NPC
  zostaje w walce 30 s do 95 m (walka portu bierze tylko bliskich).
- **[dane]** Miasta i zdarzenia (prompt 07): `gCMagicBarrier_PS` (patrz wyżej, potrzebny raport `skan.py`), `OnResetPlayer`, `OnCheatDefeat`, `ZS_Land`, `OnExit_Gorn` – bez raportu i nowych ustaleń z DLL nic nie dodano (Fix 964).
- **[brak]** Kamera celowania (tryb 2 w `PS_Ranged`), animacja cięciwy (`StartPlayAni` na przedmiocie łuku), dźwięki
  strzału poza efektem `eff_ani_fight_bow_shoot_01`, skradanie z łukiem/kuszą (`PS_Ranged_Sneak`,
  `PS_Ranged_CrossBowSneak_Loop`), skok z łukiem (`PS_Ranged_Jump`), klawisz przeładowania (0x27) na ekranie.
- **[częściowo]** Podstawowe strzelanie NPC istnieje (`FAI_Ranged`, `npcShoot`, `ZS_Attack_Shoot`).
  Do sprawdzenia z DLL i dokończenia: `_AI_Reload`/uzupełnianie amunicji, naprowadzanie pocisku NPC na kręgosłup celu
  (ścieżka 0), animacje oraz zachowanie amunicji. Nie opisuj już portu jako walczącego wyłącznie wręcz.
- **[zgad]** Fix 1088: ruchy `_None_` łuku / kuszy, gdy w ręce nie ma amunicji (`ranged.nocked` portu); kiedy dokładnie gra
  przełącza zestaw – nieodczytane (zgodnie z nazwami ruchów).
- **[brak]** Strzała wybuchowa (jakość 0x8 jak ognista – wybuch i obszar nieodczytane), strzała tępa i ostra: tylko
  obrażenia i typ z szablonu.

## Do sprawdzenia w następnym teście (log z telefonu)

- Fix 658: przy starcie `hero bow motions: stand 1, walk 1, draw 11, raise 111, powerraise 111, aim 111, recover 111,
  reload 111/111, cock 0; back slot Slot_Bow, left hand Slot_LeftHand_Weapon, hand at the slot N cm at T s` i to samo dla
  `crossbow` (cock 1, reload 1../1..). Po wybraniu łuku `ranged: <łuk> in the hand: bow (gEUseType 5), DamageAmount N`.
  Łuk na plecach, dobywany lewą ręką, bez tarczy w ręce.
- Fix 659: dobycie: `ranged: PS_Ranged 0x100837e0: bow drawn …`, `ranged: Off -> PS_Ranged_Reload`, `… -> PS_Ranged_Walk
  (reloaded)`; przytrzymanie ataku: `-> PS_Ranged_Aim (gEAction 0x28)`, `-> PS_Ranged_PowerAim`, po ~2 s `OnPowerAim_Loop
  0x10084b90: the bow fully drawn after 1.95 s, HitMultiplier 1.00`; celownik na środku (`ranged: cross-hair
  g3_hud_crossshair WxH`), bohater obraca się z kamerą. Puszczenie: `-> PS_Ranged_Shoot (gEAction 0x29)`, potem
  `-> PS_Ranged_Aim_Reload`. Bez strzał: `StartSay MissingItem`; po ostatniej `LastOneGone` i schowanie łuku. Kusza:
  `cocking the crossbow at x1.00 (FUN_100042a0: no perk)` (z perkiem ×1,5 / ×2).
- Fix 660: `ranged: Shoot 0x10086450 #N: Arrow from …, HitMultiplier M, ShootVelocity V …, DamageAmount A + B = C`;
  trafienie `ranged: Arrow struck X [in the head] at H cm high: Hit, life L -> L2 (AssessHit …)` i `fight: hero hits X for
  N (…), projectile damage C x HitMultiplier M[, head x2], + DEX/2 D`; chybienie `ranged: Arrow stuck in the world after
  T s of flight at …`. Strzała ognista przy naciągu ≥ 0,5: `set burning by FireArrow …`, zatruta: `poisoned … (CanBePoisoned:
  ranged)`. Trafiony neutralny NPC atakuje bohatera. Strzały widać w locie i wbite (60 s).
- Fix 661: przy starcie `scriptdll: PS_Ranged constants: powerTime 1.95 (… double|float|not sensible: CP value) …`;
  po strzale `ranged: Arrow taken off the bag, N left`; wybór strzał w ekwipunku: `ranged: PoisonArrow into the slot of
  the right hand (gEUseType 4)`.
- Fix 662: w logu ognia i zamrożenia `clock x12, Game.dll` zamiast `guessed`.

- Fix 652: przy wejściu do walki i zmianie pancerza `hero protection (PROT total -> GetProtection 0x1002de50, armour …):
  blade N -> M% (HUD K), …` – M ≈ 0,4 × N (najwyżej 80, z perkiem ×2 / +¼, najwyżej 90); karta postaci pokazuje K.
- Fix 653: przy trafieniu `fight: A hits B for N (…), protection blade|impact|missile P% (damage type T)`.
- Fix 654: zatruta broń: `fight: X poisoned by the hero's weapon for … s (CanBePoisoned: …)` tylko przy pchnięciu
  (PierceAttack), rąbaniu (HackAttack), broni obuchowej albo łuku; zwykły cios mieczem `not poisoned: a blade blow …`;
  czas trucizny teraz 10–60 s (Fix 657).
- Fix 655–656: przy starcie `scriptdll: burning ends in water deeper than N cm (0x101073e0 …)` (N rozsądne, nie 0). Mieczem
  ognistym/lodowym: `fight: X (species S, life left L) set burning … for 10 s` przy życiu < 100, potem `no longer burning:
  its time is up` albo `in water …`; `… frozen (CanFreeze …) … for G game s … -> T s` przy życiu < 50, NPC stoi
  zamrożony, potem `fight: X thawed`. Na golemach/trollach `not set burning (… species never burns)`. Efekty ognia i lodu
  widać na postaci (`fx: effect eff_magic_firespell_target_01 …`).

- Fix 650: przy wczytaniu komórek `bookstand <model> at x,y,z, UseType 64, ScriptUseFunc BS_Alchemy|BS_AncientWisdom|<empty>`
  (wcześniej zawsze `<absent>`); głazy orków `UseFunc OB_Heavy|OB_Medium|OB_Faring_Boulder` i progi siły w
  `orc boulder …: strength N, hold from 150|200, lift from 200|250`.
- Fix 651: przy pulpicie `bookstand: BS_… -> bs_… (Script_Game.dll 0x…): text …, gives INT +5 …, hero says
  svm_player_…` i `bookstand speech …: svm_player_…_polish.ogg, subtitle …`; drugi raz ten sam pulpit `because
  UsedByPlayer …`. Kroniki w klasztorze Nordmaru: bez zdarzenia `because game event Dargoth_Chronicles not set`.

- Fix 610–613: przy wczytaniu `scriptdll: zone reaction times: TaskTime … (0x101073ec), second warning … (0x10107534,
  as double …)` – czy liczby są sensowne (sekundy). Wejście do cudzego domu w mieście (np. Montera, Faring) →
  `zone: X perceives the hero in …: 0x1002fca0 = 1` i `zone: X ZS_ObserveSuspect` / `ZS_ReactToZone: says GetLost`;
  przy `engine functions missing: …` – lista do dorobienia. Ostatni cios → `IsDeadlyDamage … (Script_Game.dll, used`
  (już bez `not used: missing ??BPropertyRaid`). Łóżko → `sleep: PS_Interact_SleepBed …`. Raport: część 4 (przegląd
  przy starcie) i polecenia rozmów jako brakujące.

- Fix 598–600: `skill icon …` – czemu brak ikon perków (brak szablonu `It_…`, brak `Texture`, nazwa spoza
  `g3.igl`); `document It_Map_…: … (map drawn from …)`.
- Fix 595–596: karta 3 → `document It_…: kind N …, picture <nazwa> WxH` – czy księgi mają `kind 1`, a obraz księgi
  się znalazł; zakładki z ikonami.
- Fix 592–594: `g3.igl (eCImageAdmin::LoadGroupList): N images…` (jeśli `not found` albo 0 – plik ma inną nazwę lub
  zapis), `skills page: … (K with an icon in g3.igl) … back <arkusz> x,y wxh`, `spell book: …`, `icon it_perk_…:
  variants …`. Porównać okna ze zrzutami z PC.
- Fix 588–590: karta 1 → `skills page: N entries: HL_Skills_STR n …` (czy grupy nie są puste, czy wszystko nie
  trafia do Misc); karta 2 → `spell book: …`; karta 3, wybór dokumentu → `document It_…: Header '…' LeftText '…'`.
  Jeśli `LeftText ''` przy listach i księgach – teksty dokumentów zapisane inaczej niż u16.

- Fix 571: klik na skrzynię → `chest: to its gCNavOffset_PS pose X,Z (N cm away), yaw … deg: pose rotation …`, potem
  `chest: at its place (N cm off), turning … deg` i otwarcie. Jeśli zamiast tego `chest: opened where he stands (no
  gCNavOffset_PS in its record)` – encje skrzyń w plikach lokacji nie mają tej właściwości (trzeba brać z szablonu
  `.tple`). Sprawdzić, czy bohater stoi przodem do skrzyni (jak na PC).

- Fix 567–570: przy wczytaniu `music: …g3.mul: 62 fragments (… links), 42 transitions, 8 triggers`; potem
  `music: trigger …`, `music: fragment myrtana_explore_day_00 (….ogg) from N ms`, `music: state …`. Atak na
  bohatera → od razu `music: trigger fight (HandleMusicSituation) …` i `music: fragment …_fight_…`; po walce
  `trigger explore` i `transition ….ogg (fade in …)` przy najbliższym wyjściu fragmentu. Muzyka gra bez przerw.
  Szukać `not found`, `no fragment … fallbacks`, `not an Ogg Vorbis file`.

- Fix 563–566: zabicie osoby → `crime: … killed by the hero: SendPerceptionMurder (Script_Game.dll): did: …`
  (świadkowie `LastPlayerCrime … 4`, `ZS_Attack`) i `crime: Murder of …`; zabicie bandyty poza miastem → `nobody
  minds`. Cios bohatera → `scriptdll: GetPlayerSkillDamageBonus (use 2, on …) = 25/50` przy perkach 1H, obrażenia
  wyższe o tyle. Rozmowa ze strażnikiem → `scriptdll: GetPlayerCrime … (Script_Game.dll, used; ours …)`. Ogłuszenie
  przez NPC → `HasAttackReasonToKill …`.

- Fix 558–562: po wejściu do miasta `owned rooms of <miasto> (gCAIZone_PS, GetIndoorOwnerZone): N, owners named M`;
  podniesienie przedmiotu w cudzym domu przy domowniku → `theft: SendPerceptionTakeItem …` z `did: […LastPlayerCrime
  … 3 … SetTask … ZS_Attack]` i `crime: Theft of …`; poza domem `nobody minds`. Ostatni cios w walce →
  `scriptdll: IsDeadlyDamage … (Script_Game.dll, used; ours …)`; ważne linie z `DIFFERENT` i `not used: missing …`.

- Fix 543–544: linie `light … Range N, Intensity N, Color …` i w `cell …: … lights N (all cells: N with
  Range/Intensity, M guessed by the effect)`; nocą w Reddock ziemia i ściany przy pochodniach jaśniejsze.

- Fix 537: łuk myśliwski na miejscu 3 paska (log `InventoryAssureStartupItems` bez `no template:`).
- Fix 538–539: w opisie broni wiersze wymagań; założenie zbyt ciężkiej broni → komunikat i `equip refused: …`
  (np. z konsoli `give` mocnej broni); u nauczyciela wymagania atrybutów.
- Fix 540: skok do wody z dużej wysokości (ponad 7,45 s spadania) – `learned Perk_Acrobatic`.
- Fix 542: zapis i wczytanie – `weather: from the saved game: …`, pogoda ta sama co przed zapisem.

- Fix 535–536: przy ścianach, beczkach i w ciasnych chatach w Ardei obraz nie przenika przez ściany; krzak przy
  kamerze rzednie zamiast zasłaniać ekran. Jeśli „przenikanie” dotyczyło postaci (bohater lub NPC w beczkach,
  ścianach), to osobna sprawa – zrzut z miejscem.

- Fix 529–530: w walce koszt ciosu 10 (12 w trybie alternatywnym), silny 20; w trybie alternatywnym
  `blow speed by stamina (0x100042a0, sp …)`.

- Fix 520: skrzynia z wytrychem: `_AI_Unlock: It_Key_Lockpick used up, N left, lock opened|stays shut (PickBroke)`,
  przy ryzyku `chest …: _AI_Unlock difficulty 1, risky, roll N > 70: lockpick broke (PickBroke)` i głos.
- Fix 521: skok z wysokości: `hero landed: fell T s, damage … = N, hp …, ZS_HeavyLand` (i `hero fall motions: …`
  – czy jest ruch twardego lądowania). Porównać na PC, od jakiej wysokości bohater traci życie.
- Fix 522: `hero wade motions: …`, `hero swim motions: …`, `hero swim: feet N cm under the surface`; w wodzie
  `hero water: wade (mode 10)` / `swim (mode 7)` i `hero movement mode: swim (7), motions …`. Czy bohater pływa
  przy powierzchni (zrzut ekranu) i wychodzi na brzeg.
- Fix 523: `orc boulder … UseType 102, UseFunc OB_…` przy wczytaniu komórek, `hero orc boulder motions (N files)` i
  przy użyciu `orc boulder …: strength N, hold from …, lift from …: …`.
- Fix 518: zamknięta skrzynia: `chest …, stays shut: …, hero says needkey|needlockpick|…` i głos; w walce przy
  skrzyni `interaction refused: HUD_NotDuringBattle, hero says DoesntWork`; kowadło bez składników `anvil: … not made,
  hero says missingingredients`.
- Fix 519: `collision: … water N` (N > 0 przy wodzie), `hero steps in water: N cm deep` i plusk kroków; skok do
  głębokiej wody `hero dives in: water N cm deep`.

- Fix 515: w Ardei linia `collision: N triangles … , M of them alpha-tested parts of K models with a collision
  shape: <nazwy>` – czy wśród nazw są domy; NPC i bohater nie przechodzą przez drewniane ściany.

- Fix 514: `roads: the graph of NavigationMap.xnav: N links (M on a path), K connections …`; potem przy
  prowadzeniu (przewodnik, drużyna) `roads: way of …` zamiast `the roads of the start and of the goal do not meet`.

- Fix 506–508: śmierć ostateczna, ogłuszenie (`ZS_Unconscious` w logu), ochrona początkującego, `Immortal` przy
  wczytywaniu postaci.
- Fix 504–505: dźwięki otoczenia z `g3.ams`.
- Fix 511–512: deszcz i śnieg – linie `weather: precipitation …` (czy znaleziono encję, tekstura, kafelki),
  `precipitation starts/stops`, co godzinę `precipitation N drops`; dźwięk `rain_medium_01.ogg` w deszczu, wiatr w
  śnieżycy Nordmaru i w Varancie.
- Log z 9.12: brak błędów do poprawy. „Reddock_Boar_01 joins” kilka razy to stado dzików o tej samej nazwie;
  „possible cave or roof” w Reddock to skalny nawis nad osadą (bohater chodzi na tej samej wysokości).
- Fix 509–510: linie `weather:` (wczytany plik, zmiana stanu, co godzinę kolory słońca i otoczenia); Reddock o 18.

- **[brak]** Rzemiosło: ruchy przy stanowiskach grają tylko bez broni w ręku (kolejny ruch przy zamknięciu okna: brak `End`), brak dźwięku stołu alchemicznego (kocioł: `sfx_ani_couldron_stir_*`, kamień: `sfx_inv_sharpen_*` – wybór wariantu zgadywany). Jakość: zrobione tylko ostrzenie (kamień); trucizna: zgadywane tempo −5 życia/s (od Fix 654 warunki `CanBePoisoned` jak w grze); okno wyboru broni zastąpione bronią w ręku lub najsilniejszą z plecaka, jakość per wpis a nie per sztuka (rozdzielenie stosów wymaga zmian w kilkunastu miejscach liczących przedmioty po nazwie: handel, wyposażenie, pasek; log `quality: … is a stack of N` ostrzega), receptury z jakością ≠ 0 blokowane.
- **[nasz dodatek]** Fix 671: obserwowanie i wyrzucanie z domu tylko w prywatnych domach (wybór użytkownika). Reakcja
  na broń od Fix 875 działa wszędzie do 700 cm, jak w `Script_Game.dll` (0x1002f780).
  Fix 904 dodaje fallback kradzieży na otwartym terenie: brak strefy AI nie usuwa przestępstwa, jeśli można
  przypisać enklawę najbliższej osoby; widoczny żywy NPC w promieniu 10 m i 3 m wysokości uruchamia reakcję
  Kradzież 3.
  Fix 905 dodaje fallback śledzenia kradzieży skrzyń i usuwa błędne werbowanie spokojnych NPC do walki tylko
  dlatego, że bohater dobył broń. Po ogłuszeniu bohatera wcześniejsze walki są kończone; przeciwnik nie powinien
  automatycznie ponawiać ataku po wstaniu.

## Handel i używanie przedmiotów (Fix 674–677)

- **[zgad]** Dźwięk jedzenia według `UseType` (18 mięso, 17/19 owoc, 20 chleb, 23 miska, reszta `munch`): silnik
  wybiera go z ruchu `_AI_UseInventoryItem`, tego kodu nie czytaliśmy. Palenie (32) gra ruch jedzenia.
- **[brak]** Mikstura z zaklęciem (`UseType` 16 z `Spell`) to w grze `PS_MagicPotion`; port stosuje tylko jej
  `ModAttrib` i pisze to w logu.
- **[zgad]** `OnWantsToSell` dotyczy w grze przedmiotów wygenerowanych u kupca (`IsGenerated`); port traktuje tak
  wszystkie jego towary. Odmowa zdejmuje pancerz z oferty i przerywa całą wymianę (w grze odmowa dla jednego stosu).
- **[zgad]** Przyjazność kupca liczona raz przy otwarciu handlu (`GetAttitude` == 1 w interpreterze); bez DLL
  zawsze nieprzyjazny.
- **[brak]** `OnPlayerCanTransfer` (blokada przy przemianie), `PlayerOpenBook/Letter/Map`, `_AI_TakeItem`,
  `_AI_TransferItem` – bez zmian w porcie.

## Drużyna, prowadzenie, arena (Fix 684–690)

- **[zgad]** Fix 1153: tłum (`MobEnabled`) dalej niż 62000 cm od `Fireclan` odchodzi; pole +0x290 modułu z
  `FUN_100012e0` (rzutowanie na `eCWeatherAdmin`, znaczenie nieodczytane) port bierze jako ≠ 1. Sprawdzane raz na
  sekundę (w grze w wywołaniu zwrotnym stanu).
- **[zgad]** Bieg czy chód towarzysza i przewodnika (`_AI_Goto_Ext`, argumenty 0x10011e40 nieodczytane): port biegnie
  ponad 6 m. Wyjście z `ZS_GuidePlayer_Wait` po zbliżeniu bohatera na 800 cm jest z gry; „w polu widzenia” = przed
  przewodnikiem (połowa), kąt `Entity::IsInFOV` nieodczytany.
- **[nasze]** Członek drużyny poza zasięgiem przetwarzania (`Entity.ROI`) staje obok bohatera. Skrypty gry tego nie
  robią, a co robi silnik z członkami daleko – nieodczytane. Od Fix 686 nie dzieje się to w zasięgu wzroku.
- **[zgad]** Członkowie drużyny dołączeni przez historię portu (bez `partytype`) są traktowani jak typ 1 Party
  (limit jednego w `CanJoinPlayerParty`, czekanie po teleporcie).
- **[zgad]** Wiadomość `WaitPlayerParty` to `GO_SlaveDismiss` – taki klucz podaje DLL, choć nazwa sugeruje niewolnika.
- **[brak]** Fix 884: w `OnTick` (0x100b0520) nie ma choroby (+1) ani temperatury miejsca (+2 bez `Perk_ResistHeat` /
  `Perk_ResistCold`) – port daje wtedy +10. Odnawianie życia (0x100b0360) i many (0x100b0790) przeniesione w Fix
  1085–1086; brak w nich bariery magicznej (−10) i zatrucia bohatera (−5), bo port ich nie ma u bohatera.
- Fix 1010 `[zgad]`: koniec stanu intruza 15 m od minionego stanowiska strażnika (po zewnętrznej stronie); wyjątek Kap Dun (stary atak strażnika) wg opisu użytkownika.
- Fix 1042 `[zgad]`: intruz, który stał już w strefie miasta, przestaje nim być po wyjściu ze strefy którąkolwiek stroną i 15 m od stanowiska (bez warunku „zewnętrznej strony”). Dobicie intruza (powód 11): `GetZoneAttitudeToPlayer` liczone z miasta właściciela strefy, gdy właścicielem jest osoba (szef miasta, np. Varek) – w DLL osoba bez `PSEnclave` daje 1 i oszczędza bohatera; `Entity::GetAIZoneOwner` z `Script.dll` nieodczytane (do sprawdzenia po dekompilacji `Script.dll`).
- Fix 1009 `[zgad]`: strażnik bramy uznaje bohatera za wychodzącego (Behind), gdy jest bliżej środka miasta (średnie miejsce jego mieszkańców) niż punkt strażnika.
- Fix 915 `[zgad]`: miasto uznajemy za strefę intruza dopiero po minięciu strażnika (Behind), promień miasta 60 m wokół środka i zasięg reakcji 30 m to nasze; na PC strefą jest miasto jako strefa `PSEnclave` (wejście bohatera, `AssessPlayerEnterZone`), jej wielokąta port nie czyta. Zabicie przy powodzie 11 bez ruchu `FinishingAttack` (animacji dobicia).
- Fix 917 `[zgad]`: porzucenie pościgu z powodem 11 po wyjściu z miasta wg logu PC; dokładny warunek DLL i strefa miasta (nie 60 m od środka) do odczytania z logu stref (Fix 916).
- Fix 918 `[zgad]`: strefa miasta = największa zewnętrzna strefa typu 0 o poziomie ≥ 2 i polu ≥ 200 m2; właściciel strefy (osoba, np. Varek) nie jest sprawdzany, choć wg DLL o reakcji decyduje `PSEnclave`.
- Fix 942: klucze linii strażnika bramy (`DontGoFurther`, `ISaidDontGoFurther`) dopasowane po nazwach do opisu użytkownika `[zgad]`; podział na 2 ostrzeżenia też. Fix 938: dobijanie bohatera przy powodach 12/13/19/20 wg `HasAttackReasonToKill`; strażnik bramy (10) nadal tylko powala `[nasze]` (PC). Fix 936: koniec ataku od razu po wyjściu ze strefy `[nasze]` (PC: czekają w WaitForFlee ok. 6 s). Fix 934: GetZone nie sprawdza wysokości dla stref z `UnlimitedHeight`, ale w logu każda strefa ma `no` (czytnik albo znaczenie do sprawdzenia); limit ±250 cm `[zgad]`. 

- **[zgad]** Krwawy ekran przy niskim życiu (Fix 944): próg 30%, siła i puls zgadnięte; w DLL nie znaleziono progu ani obrazka efektu
  (może być w zasobach GUI/efektów, `skan.py` pokaże nazwy z `blood`/`vignette`). Do poprawy po porównaniu z PC.
- **[zgad]** Fix 965: właściciel GUID-u szablonu wybierany regułą (miejsce własnego GUID-u w nagłówku, potem najmniej GUID-ów);
  przy teleporcie nie przenosimy `Smn_Light`, nie gasimy `Smn_Mist`, nie zdejmujemy `Smn_Timebubble`.
- **[nasze]** Fix 976: ognik (opcja) – cały dodatek nasz; prędkości 900/700 cm/s i zasięg 12 m zgadnięte (porównać z New Balance).
- **[nasze]** Fix 977: ognik jako przedmiot u Sebastiana (5000 złota, sprzedaż 1500), kropka 8–12 cm z obrazka czaru Światło.

## Import zapisu z PC (Fix 986)

Pierwszy etap: bohater (miejsce, poziom, atrybuty, ekwipunek, założone rzeczy, pasek, umiejętności, zadania).
Brakuje (nie znalezione w zapisie): doświadczenia i punktów nauki (XP = minimum poziomu, LP 0), godziny i dnia,
odbytych rozmów (`known=` informacji), wpisów dziennika, reputacji, drużyny i stanu świata (zabici, skrzynie,
podniesione przedmioty, sektory historii). Zgadywane: `QuickSlot` 1..9 → miejsca 1..9, 0 → dziesiąte; gESlot
5/6 (plecy) jako założona broń.
