# Siedziba Zarazy – Turowa Gra RPG (C++ / raylib)

Projekt zaliczeniowy z przedmiotu **Podstawy programowania obiektowego w C++**.  
**Siedziba Zarazy** to okienkowa, turowa gra RPG w stylu pixel-art z systemem 3-osobowej drużyny, obozem przygotowawczym, 4 etapami z losowymi przeciwnikami i bossami, systemem awansów oraz stoperem speedrunowym (IGT).

---

## Funkcjonalności gry

- **7 klas bohaterów** o unikalnych statystykach i mechanikach walki:
  - **Wojownik** (`siła`, `pancerz`) – redukuje otrzymywane obrażenia o wartość pancerza.
  - **Mag** (`moc`, `inteligencja`) – wysokie obrażenia magiczne i dobra perswazja.
  - **Złodziej** (`zręczność`, `szczęście`) – szansa na cios krytyczny (1.5x) oraz unik.
  - **Kapłan** (`wiara`, `inteligencja`) – stabilny atak i bardzo wysoka skuteczność perswazji.
  - **Łucznik** (`sprawność`, `zręczność`) – wysoki, stabilny DPS.
  - **Gladiator** (`siła`, `furia`) – mechanika berserka (im mniej ma HP, tym mocniej bije).
  - **Bard** (`charyzma`, `zręczność`) – lekki unik oraz najwyższa moc perswazji w grze.
- **Turowy system walki (4 akcje):**
  1. **Atak** – polimorficzne wyliczenie obrażeń aktywnego bohatera.
  2. **Użycie przedmiotu** – leczenie bohatera lub zadanie obrażeń wrogowi (mikstury, żywność, zwoje).
  3. **Zmiana bohatera** – przełączenie na innego żywego członka 3-osobowej drużyny.
  4. **Próba przegadania pokojowo** – przy sukcesie przeciwnik poddaje się bez dalszej walki; przy porażce cała drużyna traci **10% aktualnego HP**.
- **System LVL i EXP skalowany od % obrażeń** – doświadczenie po walce jest dzielone pomiędzy bohaterów proporcjonalnie do ich wkładu w zadane obrażenia (przy czystej perswazji dzielone równo między żywych). Awans zwiększa maksymalne HP, leczy bohatera i polimorficznie podnosi statystyki danej klasy.
- **4 etapy fabularne (8 typów zwykłych przeciwników + 4 bossów)** – losowo generowani wrogowie skalujący się do średniego poziomu drużyny (Mroczny Las -> Stara Krypta -> Skalna Twierdza -> Siedziba Zarazy).
- **Obóz przygotowawczy (pełny CRUD)** – dodawanie, usuwanie, zamiana, wyszukiwanie i zmiana nazw bohaterów, zarządzanie ekwipunkiem i jego ulepszanie (maks. 3 poziomy na przedmiot: eliksiry i jedzenie zyskują +HP, zwoje +DMG) oraz pełna regeneracja HP.
- **Stoper speedrunowy (IGT)** – precyzyjny zegar (`std::chrono::steady_clock`) aktywny podczas walk i pauzowany na ekranach ładowania oraz w obozie.

---

## Architektura i zastosowane mechanizmy OOP

Projekt oddziela **warstwę logiki gry** od **warstwy graficznej (`GraGUI`)** – żadna klasa domenowa nie zależy od biblioteki `raylib`.

| Mechanizm OOP / C++ | Realizacja w projekcie |
| :--- | :--- |
| **Enkapsulacja i konstruktory** | Pola `private`/`protected`, konstruktory domyślne i parametryczne z listami inicjalizacyjnymi, gettery `const` oraz settery z walidacją danych (`Przedmiot`, `Postac`, `Druzyna`, `Przeciwnik`, `Timer`). |
| **Operacje na obiektach (CRUD)** | Dodawanie, usuwanie, wyszukiwanie i modyfikacja bohaterów oraz przedmiotów w klasie `Druzyna`, dostępne z poziomu ekranu wyboru drużyny i obozu. |
| **Dziedziczenie i `virtual`/`override`** | Abstrakcyjna klasa bazowa `Postac` (z wirtualnym destruktorem i metodami czysto wirtualnymi `atakuj()`, `mocPerswazji()`, `awansujStatystyki()`, `getNazwaKlasy()`, `wypisz()`) oraz 8 klas pochodnych (7 klas bohaterów + `Przeciwnik`). Klasy `Wojownik`, `Zlodziej` i `Bard` przesłaniają dodatkowo `otrzymajObrazenia()`. |
| **Polimorfizm w działaniu** | `Druzyna` przechowuje bohaterów w kontenerze `std::vector<std::unique_ptr<Postac>>`. Walka, awanse poziomów oraz wypisywanie statystyk wywołują metody polimorficznie na wskaźnikach/referencjach do `Postac`. |
| **Przeciążanie operatorów (3)** | `Przedmiot::operator==` (porównywanie i wyszukiwanie w ekwipunku), `operator<<` dla `Przedmiot` i polimorficznie dla `Postac` (generowanie opisów kart w UI), `Druzyna::operator+=` (dodawanie i sumowanie przedmiotów w plecaku). |
| **Obsługa wyjątków (`try`/`catch`/`throw`)** | Walidacja danych wejściowych (`std::invalid_argument`), indeksów (`std::out_of_range`) oraz reguł gry (`std::runtime_error`, np. przekroczenie limitu 3 bohaterów, zmiana na pokonanego lub już aktywnego bohatera). Wyjątki są przechwytywane w `GraGUI` i `main.cpp` i wyświetlane jako komunikaty w interfejsie bez zamykania programu. |
| **Relacje klas (UML)** | **Dziedziczenie** (`Postac` -> klasy bohaterów i `Przeciwnik`), **Kompozycja** (`Druzyna` posiada `Postac` przez `unique_ptr` oraz `Przedmiot`; `GraGUI` posiada `Druzyna`, `Timer`, `Walka`), **Agregacja** (`Walka` operuje na referencjach do `Druzyna` i `Przeciwnik`, nie będąc ich właścicielem). |

---

## Struktura projektu

```text
Projekt-RPG-CPP/
├── assets/                   # Grafiki pixel-art (PNG z przezroczystym tłem i tła aren)
├── docs/
│   └── uml.png               # Wyeksportowany schemat klas UML
├── libs/raylib/              # (opcjonalnie) lokalna paczka raylib – poza repozytorium (.gitignore)
├── src/
│   ├── main.cpp              # Punkt wejścia aplikacji i główny blok try/catch
│   ├── Losowanie.h           # Wspólny generator liczb losowych (losujLiczbe)
│   ├── Przedmiot.h / .cpp    # Klasa przedmiotu, enum Kategoria, operatory == i <<
│   ├── Postac.h / .cpp       # Abstrakcyjna klasa bazowa, LVL/EXP, kara % HP, operator <<
│   ├── KlasyBohaterow.h/.cpp # 7 klas pochodnych: Wojownik, Mag, Zlodziej, Kaplan, Lucznik, Gladiator, Bard
│   ├── Przeciwnik.h / .cpp   # Klasa wroga (8 zwykłych + 4 bossów) i losowe generowanie
│   ├── Druzyna.h / .cpp      # Zarządzanie 3-osobowym party, ekwipunkiem, obozem i operator +=
│   ├── Walka.h / .cpp        # Silnik walki turowej (4 akcje) i rozdział EXP za % obrażeń
│   ├── Timer.h / .cpp        # Stoper speedrunowy IGT na std::chrono::steady_clock
│   └── GraGUI.h / .cpp       # Interfejs graficzny 2D w bibliotece raylib
├── .gitattributes
├── .gitignore
├── Makefile                  # Budowanie projektu (make / mingw32-make)
└── README.md
```

---

## Schemat klas UML

Pełny diagram znajduje się w pliku [`docs/uml.png`](docs/uml.png) oraz poniżej w formie źródłowej:

```mermaid
classDiagram
    direction TB

    class Kategoria {
        <<enumeration>>
        MIKSTURA
        ZYWNOSC
        ZWOJ
    }

    class TypPrzeciwnika {
        <<enumeration>>
        GOBLIN
        BANDYTA
        SZKIELET
        UPIOR
        ORK
        GOLEM
        KULTYSTA
        DEMON
        BOSS_KROL_GOBLINOW
        BOSS_NEKROMANTA
        BOSS_WODZ_ORKOW
        BOSS_PRADAWNY_SMOK
    }

    class StanWalki {
        <<enumeration>>
        W_TRAKCIE
        WYGRANA_WALKA
        WYGRANA_PERSWAZJA
        PRZEGRANA
    }

    class Przedmiot {
        -string nazwa
        -Kategoria kategoria
        -int leczenie
        -int obrazenia
        -int ilosc
        -int poziomUlepszenia
        +MAX_POZIOM_ULEPSZENIA$ int
        +Przedmiot()
        +Przedmiot(n, kat, lecz, obr, il)
        +getNazwa() string
        +getKategoria() Kategoria
        +getLeczenie() int
        +getObrazenia() int
        +getIlosc() int
        +getPoziomUlepszenia() int
        +podniesPoziomUlepszenia() void
        +setIlosc(nowaIlosc) void
        +setLeczenie(noweLeczenie) void
        +setObrazenia(noweObrazenia) void
        +operator==(inny) bool
        +operator<<(os, p) ostream
    }

    class Postac {
        <<abstract>>
        #string nazwa
        #string idSprite
        #int hp
        #int maxHp
        #int poziom
        #int exp
        #int expDoAwansu
        +Postac()
        +Postac(n, sprite, maxHp, lvl)
        +~Postac()*
        +getNazwa() string
        +getHp() int
        +getMaxHp() int
        +getPoziom() int
        +czyZyje() bool
        +ulecz(punkty) void
        +utracProcentHp(procent) void
        +dodajExp(punkty) void
        +otrzymajObrazenia(obrazenia) void
        +atakuj()* int
        +mocPerswazji()* int
        +awansujStatystyki()* void
        +getNazwaKlasy()* string
        +wypisz(os)* void
        +operator<<(os, p) ostream
    }

    class Wojownik {
        -int sila
        -int pancerz
        +otrzymajObrazenia(obr) void
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
    }

    class Mag {
        -int moc
        -int inteligencja
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
    }

    class Zlodziej {
        -int zrecznosc
        -int szczescie
        +otrzymajObrazenia(obr) void
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
    }

    class Kaplan {
        -int wiara
        -int inteligencja
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
    }

    class Lucznik {
        -int sprawnosc
        -int zrecznosc
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
    }

    class Gladiator {
        -int sila
        -int furia
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
    }

    class Bard {
        -int charyzma
        -int zrecznosc
        +otrzymajObrazenia(obr) void
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
    }

    class Przeciwnik {
        -TypPrzeciwnika typ
        -int silaAtaku
        -int upor
        -int nagrodaExp
        -bool boss
        +atakuj() int
        +mocPerswazji() int
        +awansujStatystyki() void
        +getNazwaKlasy() string
        +wypisz(os) void
        +stworz(typ, poziom)$ Przeciwnik
        +generujLosowego(poziom, etap)$ Przeciwnik
        +generujBossa(etap, poziom)$ Przeciwnik
    }

    class Druzyna {
        -string nazwa
        -size_t aktywnyIndeks
        +MAX_ROZMIAR$ size_t
        +stworzBohatera(nrKlasy, imie)$ unique_ptr~Postac~
        +dodajBohatera(bohater) void
        +usunBohatera(indeks) void
        +zamienBohateraWSkladzie(indeks, nowy) void
        +znajdzBohatera(imie) Postac*
        +operator+=(p) Druzyna
        +znajdzPrzedmiot(nazwa) Przedmiot*
        +ulepszPrzedmiot(indeks, lecz, obr) void
        +zmienAktywnego(indeks) void
        +karaZaPerswazje(procent) void
        +odpocznijWObozie() void
        +czyKtosZyje() bool
        +getSredniPoziom() int
    }

    class Walka {
        -vector~int~ zadaneObrazenia
        -StanWalki stan
        -int numerTury
        +Walka(d, p)
        +akcjaAtak() string
        +akcjaUzyjPrzedmiotu(indeks) string
        +akcjaZmianaBohatera(indeks) string
        +akcjaPrzegadaj() string
    }

    class Timer {
        -time_point czasStartu
        -double zakumulowaneSekundy
        -bool aktywny
        +start() void
        +pauza() void
        +wznow() void
        +getSformatowanyCzas() string
    }

    class GraGUI {
        -map~string, Texture2D~ tekstury
        -EkranGry ekran
        -int aktualnyEtap
        +uruchom() void
    }

    Postac <|-- Wojownik
    Postac <|-- Mag
    Postac <|-- Zlodziej
    Postac <|-- Kaplan
    Postac <|-- Lucznik
    Postac <|-- Gladiator
    Postac <|-- Bard
    Postac <|-- Przeciwnik

    Druzyna "1" *-- "0..3" Postac
    Druzyna "1" *-- "0..*" Przedmiot
    Walka "1" o-- "1" Druzyna
    Walka "1" o-- "1" Przeciwnik
    GraGUI "1" *-- "1" Druzyna
    GraGUI "1" *-- "1" Timer
    GraGUI "1" *-- "0..1" Walka
    GraGUI "1" *-- "0..1" Przeciwnik
    Przedmiot --> Kategoria
    Przeciwnik --> TypPrzeciwnika
    Walka --> StanWalki
```

---

## Wymagania, kompilacja i uruchomienie

### Wymagania
- Kompilator C++ wspierający standard **C++17** (np. `g++` z pakietu MinGW-w64 / MSYS2).
- Biblioteka graficzna **raylib 5.x**.

### Kompilacja (Windows / MSYS2 UCRT64)
1. Zainstaluj bibliotekę raylib:
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-raylib
   ```
2. Skompiluj i uruchom grę z głównego katalogu projektu (przez `Makefile`):
   ```bash
   mingw32-make
   ./gra.exe
   ```
   lub bezpośrednio kompilatorem:
   ```bash
   g++ -std=c++17 -Wall -Wextra src/*.cpp -lraylib -lopengl32 -lgdi32 -lwinmm -o gra.exe
   ./gra.exe
   ```

### Kompilacja z lokalną biblioteką (`libs/raylib/`)
Jeżeli używasz ręcznie pobranej paczki `raylib` (`include/` i `lib/` umieszczone w `libs/raylib/`), `Makefile` wykryje ją automatycznie (`mingw32-make`). Można też skompilować ręcznie:
```bash
g++ -std=c++17 -Wall -Wextra -Ilibs/raylib/include src/*.cpp -Llibs/raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -o gra.exe
./gra.exe
```

*(Uruchamiaj plik `gra.exe` z głównego katalogu projektu, aby poprawnie wczytać zasoby graficzne z folderu `assets/`.)*

---

## Przykłady działania programu

1. **Menu główne i wybór drużyny:** Gracz wybiera 3 bohaterów spośród 7 dostępnych klas (np. Wojownik, Mag, Bard). Próba dodania 4. postaci wywołuje wyjątek `std::runtime_error`, przechwytywany i wyświetlany jako komunikat w interfejsie.
2. **Obóz przygotowawczy:** Przed każdym z 4 etapów gracz może zregenerować zdrowie całej drużyny, zmienić imię bohatera, wyszukać postać lub przedmiot po nazwie, wymienić klasę w slocie albo ulepszyć mikstury i zwoje.
3. **Przykładowa tura walki (log bitewny):**
   ```text
   Rozpoczyna sie starcie z: Goblin! Wybierz akcje.
   > [ATAK] Wojownik atakuje i zadaje 32 obrazen! Goblin zadaje 6 obrazen bohaterowi Wojownik.
   > [ZMIANA] Zmiana! Na arene wchodzi Bard. Goblin zadaje 12 obrazen bohaterowi Bard.
   > [PERSWAZJA] Bard przekonuje Goblin do pokojowego poddania sie! Zdobyty EXP: Wojownik +55 (100% obr.)
   ```
4. **Nieudana perswazja i obsługa błędów:**
   ```text
   > [PERSWAZJA] Perswazja nieudana! Cala druzyna traci 10% aktualnego HP.
   > [ZMIANA na aktywnego] Blad: Ten bohater jest juz aktywny na arenie
   ```
5. **Ekran końcowy:** Po pokonaniu Slavemente Wesolkova, bossa Etapu 4 (lub porażce drużyny) wyświetlany jest końcowy stan bohaterów oraz wynik czasowy speedrunu (IGT), np. `02:41.37`.

---

## Autorzy i podziękowania (Credits)

- **Projekt, architektura i kod (C++ / raylib):** [sknmsth (GitHub)](https://github.com/sknmsth)
- **Grafika pixel-art bohaterów:** [@izode3 (Twitter / X)](https://x.com/izode3)