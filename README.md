# Siedziba Zarazy – Turowa Gra RPG (C++ / raylib)

Projekt zaliczeniowy z przedmiotu **Podstawy programowania obiektowego w C++**.  
**Siedziba Zarazy** to okienkowa, turowa gra RPG w stylu pixel-art z 3-osobową drużyną, obozem przygotowawczym, 4 etapami fabularnymi, systemem 3 umiejętności na klasę, animacjami walki oraz stoperem speedrunowym (IGT).

---

## Funkcjonalności gry

- **7 klas bohaterów** (każda posiada **3 unikalne umiejętności** odblokowywane na LVL 1, 2 i 3):
  - **Wojownik** (`siła`, `pancerz`) – redukuje otrzymywane obrażenia o wartość pancerza.
  - **Mag** (`moc`, `inteligencja`) – wysokie obrażenia magiczne i leczenie z *Wyssania Many*.
  - **Złodziej** (`zręczność`, `szczęście`) – szansa na cios krytyczny (1.5x) oraz unik.
  - **Kapłan** (`wiara`, `inteligencja`) – leczenie w walce i bardzo wysoka skuteczność perswazji.
  - **Łucznik** (`sprawność`, `zręczność`) – wysoki, stabilny DPS.
  - **Gladiator** (`siła`, `furia`) – mechanika berserka (im mniej ma HP, tym mocniej bije).
  - **Bard** (`charyzma`, `zręczność`) – szansa na unik oraz najwyższa moc perswazji w grze.
- **Turowy system walki (4 akcje) + animacje:**
  1. **Atak (3 umiejętności)** – polimorficzny wybór umiejętności odblokowanych poziomem bohatera.
  2. **Użycie przedmiotu** – leczenie bohatera (z blokadą użycia przy pełnym HP) lub zadanie obrażeń wrogowi.
  3. **Zmiana bohatera** – przełączenie na innego żywego członka 3-osobowej drużyny.
  4. **Próba przegadania pokojowo** – przy sukcesie wróg poddaje się bez walki; przy porażce cała drużyna traci **10% aktualnego HP**.
  - Atakujące postacie podskakują w trakcie ciosu, a trafione drgają i podświetlają się na czerwono.
- **System LVL i EXP skalowany od % obrażeń** – doświadczenie po walce dzielone jest proporcjonalnie do wkładu bohaterów w zadane obrażenia (przy czystej perswazji dzielone równo między żywych). Awans podnosi `maxHp` (+15), leczy o +15 HP i polimorficznie rozwija statystyki klasy.
- **4 etapy fabularne (8 losowych przeciwników + 4 bossów):**
  1. **Mroczny Las** (Goblin, Bandyta) – boss: Król Goblinów **LOŚKA**
  2. **Stara Krypta** (Szkielet, Upiór) – boss: Nekromanta **Ojciec Krzychu**
  3. **Skalna Twierdza** (Ork, Golem) – boss: Pradawny Smok **Jakub Pieniądz**
  4. **Siedziba Zarazy** (Kultysta, Demon) – finałowy boss: Król Orków **Slavemente Wesolkov**
- **Obóz przygotowawczy (pełny CRUD)** – dodawanie, usuwanie, zamiana, wyszukiwanie i zmiana nazw bohaterów, zarządzanie ekwipunkiem, ulepszanie przedmiotów (maks. 3 poziomy: leczenie +HP, zwoje +DMG) oraz **odpoczynek w obozie z limitem 1 na etap**.
- **Stoper speedrunowy (IGT)** – precyzyjny zegar (`std::chrono::steady_clock`) aktywny podczas walk i pauzowany na ekranach ładowania oraz w obozie.

---

## Architektura i zastosowane mechanizmy OOP

Projekt oddziela **warstwę logiki gry** od **warstwy graficznej (`GraGUI`)** – żadna klasa domenowa nie zależy od biblioteki `raylib`.

| Mechanizm OOP / C++ | Realizacja w projekcie |
| :--- | :--- |
| **Enkapsulacja i konstruktory** | Pola `private`/`protected`, konstruktory domyślne i parametryczne z listami inicjalizacyjnymi, gettery `const` oraz settery z walidacją danych (`Przedmiot`, `Postac`, `Druzyna`, `Przeciwnik`, `Timer`). |
| **Operacje na obiektach (CRUD)** | Dodawanie, usuwanie, wyszukiwanie i modyfikacja bohaterów oraz przedmiotów w klasie `Druzyna`, dostępne z poziomu ekranu wyboru drużyny i obozu. |
| **Dziedziczenie i `virtual`/`override`** | Abstrakcyjna klasa bazowa `Postac` (wirtualny destruktor, metody czysto wirtualne `atakuj()`, `mocPerswazji()`, `awansujStatystyki()`, `getNazwaKlasy()`, `wypisz()` oraz wirtualne `otrzymajObrazenia()`, `getUmiejetnosci()`, `uzyjUmiejetnosci()`) i 8 klas pochodnych (7 klas bohaterów + `Przeciwnik`). |
| **Polimorfizm w działaniu** | `Druzyna` przechowuje bohaterów w `std::vector<std::unique_ptr<Postac>>`. Walka, umiejętności, awanse i wypisywanie statystyk działają polimorficznie na wskaźnikach/referencjach do `Postac`. |
| **Przeciążanie operatorów (3)** | `Przedmiot::operator==`, `operator<<` (dla `Przedmiot` i polimorficznie dla `Postac`), `Druzyna::operator+=`. |
| **Obsługa wyjątków (`try`/`catch`/`throw`)** | Walidacja danych (`std::invalid_argument`), indeksów (`std::out_of_range`) oraz reguł gry (`std::runtime_error`, np. limit 3 bohaterów, zablokowana umiejętność, brak odpoczynków, eliksir przy pełnym HP). Wyjątki przechwytywane są w `GraGUI` i `main.cpp`. |
| **Relacje klas (UML)** | **Dziedziczenie** (`Postac` -> klasy bohaterów i `Przeciwnik`), **Kompozycja** (`Druzyna` -> `Postac` przez `unique_ptr` oraz `Przedmiot`; `GraGUI` -> `Druzyna`, `Timer`, `Walka`), **Agregacja** (`Walka` -> referencje do `Druzyna` i `Przeciwnik`). |

---

## Struktura projektu

```text
Projekt-RPG-CPP/
├── assets/                   # Grafiki pixel-art (PNG bohaterów, wrogów, bossów i teł aren)
├── docs/
│   └── uml.png               # Wyeksportowany schemat klas UML
├── src/
│   ├── main.cpp              # Punkt wejścia i główny blok try/catch
│   ├── Losowanie.h           # Wspólny generator liczb losowych (losujLiczbe)
│   ├── Przedmiot.h / .cpp    # Klasa przedmiotu, enum Kategoria, ulepszenia, operatory == i <<
│   ├── Postac.h / .cpp       # Abstrakcyjna klasa bazowa, LVL/EXP, Umiejetnosc, WynikAtaku
│   ├── KlasyBohaterow.h/.cpp # 7 klas pochodnych z 3 umiejętnościami na klasę
│   ├── Przeciwnik.h / .cpp   # 8 zwykłych przeciwników + 4 bossów i metody fabrykujące
│   ├── Druzyna.h / .cpp      # 3-osobowe party, ekwipunek, limit odpoczynków, CRUD, operator +=
│   ├── Walka.h / .cpp        # Silnik walki turowej (4 akcje) i rozdział EXP za % obrażeń
│   ├── Timer.h / .cpp        # Stoper speedrunowy IGT na std::chrono::steady_clock
│   └── GraGUI.h / .cpp       # Interfejs graficzny 2D i animacje w bibliotece raylib
├── .gitignore
├── Makefile                  # Budowanie projektu (mingw32-make / mingw32-make static)
└── README.md
```

---

## Schemat klas UML

Pełny diagram znajduje się w pliku [`docs/uml.png`](docs/uml.png) oraz poniżej w formie źródłowej Mermaid:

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
        +ulecz(punkty) void
        +utracProcentHp(procent) void
        +dodajExp(punkty) void
        +otrzymajObrazenia(obrazenia) void
        +atakuj()* int
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(indeks) WynikAtaku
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
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(idx) WynikAtaku
        +mocPerswazji() int
        +awansujStatystyki() void
    }

    class Mag {
        -int moc
        -int inteligencja
        +atakuj() int
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(idx) WynikAtaku
        +mocPerswazji() int
        +awansujStatystyki() void
    }

    class Zlodziej {
        -int zrecznosc
        -int szczescie
        +otrzymajObrazenia(obr) void
        +atakuj() int
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(idx) WynikAtaku
        +mocPerswazji() int
        +awansujStatystyki() void
    }

    class Kaplan {
        -int wiara
        -int inteligencja
        +atakuj() int
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(idx) WynikAtaku
        +mocPerswazji() int
        +awansujStatystyki() void
    }

    class Lucznik {
        -int sprawnosc
        -int zrecznosc
        +atakuj() int
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(idx) WynikAtaku
        +mocPerswazji() int
        +awansujStatystyki() void
    }

    class Gladiator {
        -int sila
        -int furia
        +atakuj() int
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(idx) WynikAtaku
        +mocPerswazji() int
        +awansujStatystyki() void
    }

    class Bard {
        -int charyzma
        -int zrecznosc
        +otrzymajObrazenia(obr) void
        +atakuj() int
        +getUmiejetnosci() vector~Umiejetnosc~
        +uzyjUmiejetnosci(idx) WynikAtaku
        +mocPerswazji() int
        +awansujStatystyki() void
    }

    class Przeciwnik {
        -TypPrzeciwnika typ
        -int silaAtaku
        -int upor
        -int nagrodaExp
        -bool boss
        +atakuj() int
        +mocPerswazji() int
        +stworz(typ, poziom)$ Przeciwnik
        +generujLosowego(poziom, etap)$ Przeciwnik
        +generujBossa(etap, poziom)$ Przeciwnik
    }

    class Druzyna {
        -string nazwa
        -size_t aktywnyIndeks
        -int pozostaleOdpoczynki
        +MAX_ROZMIAR$ size_t
        +MAX_ODPOCZYNKOW$ int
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
        +resetujOdpoczynki() void
    }

    class Walka {
        -vector~int~ zadaneObrazenia
        -StanWalki stan
        -int numerTury
        +Walka(d, p)
        +akcjaAtak(indeksUmiejetnosci) string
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
- Kompilator C++ wspierający standard **C++17** (`g++` / MinGW-w64 / MSYS2).
- Biblioteka graficzna **raylib 5.x**.

### Kompilacja i uruchomienie
```bash
mingw32-make
./gra.exe
```
Budowanie przenośnej wersji statycznej (bez wymaganych plików DLL na innym komputerze):
```bash
mingw32-make static
```

*(Uruchamiaj `gra.exe` z głównego katalogu projektu, aby poprawnie wczytać zasoby z folderu `assets/`.)*

---

## Autorzy i podziękowania (Credits)

- **Projekt, architektura i kod (C++ / raylib):** [sknmsth (GitHub)](https://github.com/sknmsth)
- **Grafika pixel-art bohaterów:** [@izode3 (Twitter / X)](https://x.com/izode3)