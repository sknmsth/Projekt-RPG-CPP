#include "GraGUI.h"
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <vector>
#include <cmath>

namespace {
    const int BONUS_ULEPSZENIA_HP = 10;
    const int BONUS_ULEPSZENIA_DMG = 5;
    const float CZAS_ANIMACJI = 0.35f;
}

void GraGUI::rysujTekst(const char* tekst, int x, int y, int rozmiar, Color kolor) const {
    int przesuniecie = rozmiar >= 30 ? 3 : 2;
    DrawText(tekst, x + przesuniecie, y + przesuniecie, rozmiar, Color{0, 0, 0, 200});
    DrawText(tekst, x, y, rozmiar, kolor);
}

GraGUI::GraGUI()
    : druzyna("Smialkowie"),
      ekran(EkranGry::MENU_GLOWNE),
      nastepnyEkranPoLoading(EkranGry::OBOZ),
      podmenuWalki(PodmenuWalki::GLOWNE),
      aktualnyEtap(1),
      numerWalkiWEtapie(1),
      wybranySlotOboz(0),
      wybranyPrzedmiotOboz(0),
      czasLoading(0.0f),
      maxCzasLoading(2.0f),
      animAtakBohater(0.0f),
      animObrazeniaBohater(0.0f),
      animAtakWrog(0.0f),
      animObrazeniaWrog(0.0f),
      wygranaGra(false),
      zamknijGre(false) {}

void GraGUI::wczytajTeksture(const std::string& id) {
    std::string sciezka = "assets/" + id + ".png";
    if (FileExists(sciezka.c_str())) {
        Texture2D tex = LoadTexture(sciezka.c_str());
        SetTextureFilter(tex, TEXTURE_FILTER_POINT);
        tekstury[id] = tex;
    }
}

void GraGUI::wczytajWszystkieTekstury() {
    std::vector<std::string> listaId = {
        "wojownik", "mag", "zlodziej", "kaplan", "lucznik", "gladiator", "bard",
        "goblin", "bandyta", "szkielet", "upior", "ork", "golem", "kultysta", "demon",
        "boss_krol_goblinow", "boss_nekromanta", "boss_wodz_orkow", "boss_pradawny_smok",
        "tlo_las", "tlo_krypta", "tlo_twierdza", "tlo_cytadela",
        "ikona_mikstura", "ikona_zywnosc", "ikona_zwoj"
    };
    for (size_t i = 0; i < listaId.size(); ++i) {
        wczytajTeksture(listaId[i]);
    }
}

void GraGUI::zwolnijTekstury() {
    for (auto it = tekstury.begin(); it != tekstury.end(); ++it) {
        UnloadTexture(it->second);
    }
    tekstury.clear();
}

void GraGUI::resetujGre() {
    aktualnaWalka.reset();
    aktualnyPrzeciwnik.reset();
    druzyna = Druzyna("Smialkowie");
    druzyna += Przedmiot("Mikstura HP", Kategoria::MIKSTURA, 50, 0, 4);
    druzyna += Przedmiot("Chleb", Kategoria::ZYWNOSC, 25, 0, 3);
    druzyna += Przedmiot("Zwoj Ognia", Kategoria::ZWOJ, 0, 35, 2);
    timer.reset();
    aktualnyEtap = 1;
    numerWalkiWEtapie = 1;
    wybranySlotOboz = 0;
    wybranyPrzedmiotOboz = 0;
    animAtakBohater = 0.0f;
    animObrazeniaBohater = 0.0f;
    animAtakWrog = 0.0f;
    animObrazeniaWrog = 0.0f;
    wygranaGra = false;
    podmenuWalki = PodmenuWalki::GLOWNE;
    logWalki.clear();
    komunikatStatus.clear();
    komunikatBlad.clear();
    buforTekstu.clear();
}

void GraGUI::uruchomLoading(const std::string& tekst, float sekundy, EkranGry cel) {
    timer.pauza();
    tekstLoading = tekst;
    czasLoading = 0.0f;
    maxCzasLoading = sekundy;
    nastepnyEkranPoLoading = cel;
    komunikatBlad.clear();
    ekran = EkranGry::LOADING;
}

void GraGUI::rozpocznijKolejnaWalke() {
    aktualnaWalka.reset();
    if (numerWalkiWEtapie == 1) {
        aktualnyPrzeciwnik = std::make_unique<Przeciwnik>(
            Przeciwnik::generujLosowego(druzyna.getSredniPoziom(), aktualnyEtap)
        );
    } else {
        aktualnyPrzeciwnik = std::make_unique<Przeciwnik>(
            Przeciwnik::generujBossa(aktualnyEtap, druzyna.getSredniPoziom())
        );
    }
    aktualnaWalka = std::make_unique<Walka>(druzyna, *aktualnyPrzeciwnik);
    podmenuWalki = PodmenuWalki::GLOWNE;
    animAtakBohater = 0.0f;
    animObrazeniaBohater = 0.0f;
    animAtakWrog = 0.0f;
    animObrazeniaWrog = 0.0f;
    komunikatBlad.clear();
    logWalki = "Rozpoczyna sie starcie z: " + aktualnyPrzeciwnik->getNazwa() + "! Wybierz akcje.";
    timer.wznow();
}

void GraGUI::przyznajLupPoWalce() {
    if (numerWalkiWEtapie == 1) {
        druzyna += Przedmiot("Mikstura HP", Kategoria::MIKSTURA, 50, 0, 1);
    } else {
        druzyna += Przedmiot("Mikstura HP", Kategoria::MIKSTURA, 50, 0, 2);
        druzyna += Przedmiot("Zwoj Ognia", Kategoria::ZWOJ, 0, 35, 1);
    }
}

void GraGUI::obsluzKlawiatureTekstu() {
    int znak = GetCharPressed();
    while (znak > 0) {
        if (znak >= 32 && znak <= 125 && buforTekstu.size() < 20) {
            buforTekstu.push_back(static_cast<char>(znak));
        }
        znak = GetCharPressed();
    }
    if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !buforTekstu.empty()) {
        buforTekstu.pop_back();
    }
}

bool GraGUI::rysujPrzycisk(Rectangle prostokat, const std::string& tekst, Color bazowy, Color najazd, int rozmiarCzcionki) const {
    Vector2 mysz = GetMousePosition();
    bool nad = CheckCollisionPointRec(mysz, prostokat);
    Color kolor = nad ? najazd : bazowy;

    DrawRectangleRec(prostokat, kolor);
    DrawRectangleLinesEx(prostokat, 3.0f, Color{230, 220, 195, 255});

    int szerTekstu = MeasureText(tekst.c_str(), rozmiarCzcionki);
    int tx = static_cast<int>(prostokat.x + (prostokat.width - static_cast<float>(szerTekstu)) / 2.0f);
    int ty = static_cast<int>(prostokat.y + (prostokat.height - static_cast<float>(rozmiarCzcionki)) / 2.0f);
    rysujTekst(tekst.c_str(), tx, ty, rozmiarCzcionki, WHITE);

    return nad && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void GraGUI::rysujPasek(Rectangle prostokat, int wartosc, int maksimum, Color wypelnienie, Color tlo) const {
    DrawRectangleRec(prostokat, tlo);
    if (maksimum > 0 && wartosc > 0) {
        float procent = static_cast<float>(wartosc) / static_cast<float>(maksimum);
        if (procent > 1.0f) {
            procent = 1.0f;
        }
        Rectangle wyp = {prostokat.x, prostokat.y, prostokat.width * procent, prostokat.height};
        DrawRectangleRec(wyp, wypelnienie);
    }
    DrawRectangleLinesEx(prostokat, 2.0f, Color{220, 220, 220, 255});
}

void GraGUI::rysujTekstZawijany(const std::string& tekst, int x, int y, int maxSzerokosc, int rozmiar, Color kolor) const {
    std::istringstream iss(tekst);
    std::string slowo;
    std::string linia;
    int aktualnyY = y;

    while (iss >> slowo) {
        std::string test = linia.empty() ? slowo : (linia + " " + slowo);
        if (MeasureText(test.c_str(), rozmiar) > maxSzerokosc && !linia.empty()) {
            rysujTekst(linia.c_str(), x, aktualnyY, rozmiar, kolor);
            aktualnyY += rozmiar + 6;
            linia = slowo;
        } else {
            linia = test;
        }
    }
    if (!linia.empty()) {
        rysujTekst(linia.c_str(), x, aktualnyY, rozmiar, kolor);
    }
}

void GraGUI::rysujSpriteLubPlaceholder(const std::string& id, Rectangle obszar, Color kolorZastepczy, Color tint) const {
    auto it = tekstury.find(id);
    if (it != tekstury.end()) {
        Texture2D tex = it->second;
        float skalaX = obszar.width / static_cast<float>(tex.width);
        float skalaY = obszar.height / static_cast<float>(tex.height);
        float skala = std::min(skalaX, skalaY);
        float docW = static_cast<float>(tex.width) * skala;
        float docH = static_cast<float>(tex.height) * skala;
        float docX = obszar.x + (obszar.width - docW) / 2.0f;
        float docY = obszar.y + (obszar.height - docH) / 2.0f;

        Rectangle src = {0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)};
        Rectangle dst = {docX, docY, docW, docH};
        DrawTexturePro(tex, src, dst, Vector2{0.0f, 0.0f}, 0.0f, tint);
    } else {
        Color kolorBox = (tint.r == 255 && tint.g < 150) ? tint : kolorZastepczy;
        DrawRectangleRec(obszar, kolorBox);
        DrawRectangleLinesEx(obszar, 3.0f, WHITE);
        int szer = MeasureText(id.c_str(), 18);
        rysujTekst(id.c_str(),
                 static_cast<int>(obszar.x + (obszar.width - static_cast<float>(szer)) / 2.0f),
                 static_cast<int>(obszar.y + obszar.height / 2.0f - 9.0f),
                 18, WHITE);
    }
}

std::string GraGUI::opisEtapu(int etap) const {
    switch (etap) {
        case 1: return "ETAP 1: MROCZNY LAS - Przedrzyj sie przez zasadzki i pokonaj Krola Goblinow LOSKE. Wskazowka: Bard i Kaplan swietnie negocjuja!";
        case 2: return "ETAP 2: STARA KRYPTA - W mrocznych katakumbach rzadzi Nekromanta Ojciec Krzychu. Zlodziej potrafi unikac ciosow!";
        case 3: return "ETAP 3: SKALNA TWIERDZA - Gorskich szczytow strzeze Pradawny Smok Jakub Pieniadz. Gladiator bije mocniej na niskim HP!";
        case 4: return "ETAP 4: SIEDZIBA ZARAZY - Czas na finalowe starcie z Krolem Orkow Slavemente Wesolkovem! Uzyj wszystkich zasobow!";
        default: return "Przygotowanie do wyprawy...";
    }
}

std::string GraGUI::nazwaTlaEtapu(int etap) const {
    switch (etap) {
        case 1: return "tlo_las";
        case 2: return "tlo_krypta";
        case 3: return "tlo_twierdza";
        case 4: return "tlo_cytadela";
        default: return "tlo_las";
    }
}

Color GraGUI::kolorTlaEtapu(int etap) const {
    switch (etap) {
        case 1: return Color{22, 42, 28, 255};
        case 2: return Color{26, 24, 42, 255};
        case 3: return Color{44, 34, 28, 255};
        case 4: return Color{48, 18, 24, 255};
        default: return Color{20, 20, 30, 255};
    }
}

void GraGUI::aktualizujIRysujMenu() {
    ClearBackground(Color{18, 18, 28, 255});
    DrawRectangleLinesEx(Rectangle{30, 30, 1220, 660}, 4.0f, Color{200, 175, 110, 255});

    const char* tytul = "SIEDZIBA ZARAZY - TUROWE RPG";
    int szerTytulu = MeasureText(tytul, 44);
    rysujTekst(tytul, (1280 - szerTytulu) / 2, 105, 44, Color{240, 210, 120, 255});

    std::string fabula = "Krol Orkow Slavemente Wesolkov skazil kraine z Siedziby Zarazy, a drogi do jego twierdzy "
                         "strzega jego najgrozniejsi sojusznicy: Krol Goblinow LOSKA, Nekromanta Ojciec Krzychu "
                         "oraz Pradawny Smok Jakub Pieniadz. Zbierz 3-osobowa druzyne, walcz lub negocjuj pokojowo "
                         "i pokonaj zaraze w jak najlepszym czasie speedrunu!";
    rysujTekstZawijany(fabula, 170, 205, 940, 23, Color{220, 220, 230, 255});

    const char* autorTxt = "Projekt i kod: https://github.com/sknmsth";
    int szerAutor = MeasureText(autorTxt, 20);
    rysujTekst(autorTxt, (1280 - szerAutor) / 2, 610, 20, Color{185, 190, 210, 255});

    const char* grafikTxt = "Grafika bohaterow: @izode3 (Twitter/X)";
    int szerGrafik = MeasureText(grafikTxt, 20);
    rysujTekst(grafikTxt, (1280 - szerGrafik) / 2, 640, 20, Color{185, 190, 210, 255});

    if (rysujPrzycisk(Rectangle{440, 410, 400, 75}, "NOWA GRA / SPEEDRUN", Color{45, 110, 65, 255}, Color{60, 145, 85, 255}, 24)) {
        resetujGre();
        ekran = EkranGry::WYBOR_DRUZYNY;
    }

    if (rysujPrzycisk(Rectangle{490, 515, 300, 60}, "WYJSCIE", Color{120, 40, 45, 255}, Color{160, 55, 60, 255}, 22)) {
        zamknijGre = true;
    }
}

void GraGUI::aktualizujIRysujWyborDruzyny() {
    ClearBackground(Color{22, 24, 34, 255});
    rysujTekst("WYBIERZ 3 BOHATEROW DO DRUZYNY", 40, 25, 32, Color{240, 210, 120, 255});
    rysujTekst("Kliknij klase po lewej, aby dodac do party (max 3).", 40, 65, 20, Color{190, 195, 210, 255});

    std::vector<std::string> nazwy = {
        "1. Wojownik (Sila/Pancerz)",
        "2. Mag (Moc/Inteligencja)",
        "3. Zlodziej (Zrecz/Szczescie)",
        "4. Kaplan (Wiara/Inteligencja)",
        "5. Lucznik (Sprawnosc/Zrecz)",
        "6. Gladiator (Sila/Furia)",
        "7. Bard (Charyzma/Zrecznosc)"
    };
    std::vector<std::string> spriteId = {
        "wojownik", "mag", "zlodziej", "kaplan", "lucznik", "gladiator", "bard"
    };

    for (int i = 0; i < 7; ++i) {
        float y = 110.0f + static_cast<float>(i) * 76.0f;
        rysujSpriteLubPlaceholder(spriteId[i], Rectangle{40, y, 64, 64}, Color{60, 70, 95, 255});
        if (rysujPrzycisk(Rectangle{115, y, 470, 64}, nazwy[i], Color{45, 52, 74, 255}, Color{68, 82, 115, 255}, 20)) {
            try {
                druzyna.dodajBohatera(Druzyna::stworzBohatera(i + 1));
                komunikatBlad.clear();
            } catch (const std::exception& e) {
                komunikatBlad = e.what();
            }
        }
    }

    DrawRectangle(630, 105, 610, 445, Color{30, 32, 46, 255});
    DrawRectangleLinesEx(Rectangle{630, 105, 610, 445}, 3.0f, Color{190, 170, 120, 255});
    std::string naglowekParty = "TWOJA DRUZYNA (" + std::to_string(druzyna.getLiczbaBohaterow()) + "/3)";
    rysujTekst(naglowekParty.c_str(), 655, 120, 26, WHITE);

    for (size_t i = 0; i < druzyna.getLiczbaBohaterow(); ++i) {
        float y = 165.0f + static_cast<float>(i) * 120.0f;
        const Postac& b = druzyna.getBohater(i);
        rysujSpriteLubPlaceholder(b.getIdSprite(), Rectangle{655, y, 90, 95}, Color{50, 95, 70, 255});

        std::ostringstream oss;
        oss << b;
        rysujTekstZawijany(oss.str(), 760, static_cast<int>(y) + 10, 340, 18, WHITE);

        if (rysujPrzycisk(Rectangle{1115, y + 25, 105, 45}, "USUN", Color{140, 45, 45, 255}, Color{180, 60, 60, 255}, 18)) {
            try {
                druzyna.usunBohatera(i);
                komunikatBlad.clear();
                break;
            } catch (const std::exception& e) {
                komunikatBlad = e.what();
            }
        }
    }

    if (!komunikatBlad.empty()) {
        DrawRectangle(630, 560, 610, 42, Color{130, 30, 35, 255});
        rysujTekst(("Blad: " + komunikatBlad).c_str(), 645, 571, 20, WHITE);
    }

    if (rysujPrzycisk(Rectangle{630, 615, 610, 65}, "START WYPRAWY (WEJDZ DO OBOZU)", Color{45, 125, 70, 255}, Color{60, 160, 90, 255}, 24)) {
        if (druzyna.getLiczbaBohaterow() < Druzyna::MAX_ROZMIAR) {
            komunikatBlad = "Wybierz pelna druzyne 3 bohaterow!";
        } else {
            timer.start();
            timer.pauza();
            komunikatStatus = "Witaj w obozie przed Etapem 1. Mozesz edytowac sklad i ekwipunek.";
            komunikatBlad.clear();
            ekran = EkranGry::OBOZ;
        }
    }
}

void GraGUI::aktualizujIRysujOboz() {
    obsluzKlawiatureTekstu();
    ClearBackground(Color{24, 26, 36, 255});

    DrawRectangle(0, 0, 1280, 68, Color{16, 18, 26, 255});
    std::string naglowek = "OBOZ - " + druzyna.getNazwa() + " | PRZED ETAPEM " + std::to_string(aktualnyEtap) + "/4";
    rysujTekst(naglowek.c_str(), 30, 20, 26, Color{240, 210, 120, 255});
    std::string czasTxt = "CZAS (PAUZA): " + timer.getSformatowanyCzas();
    rysujTekst(czasTxt.c_str(), 940, 22, 24, Color{120, 220, 255, 255});

    rysujTekst("DRUZYNA (kliknij, aby zaznaczyc):", 30, 82, 22, Color{240, 210, 120, 255});
    if (wybranySlotOboz >= druzyna.getLiczbaBohaterow() && druzyna.getLiczbaBohaterow() > 0) {
        wybranySlotOboz = druzyna.getLiczbaBohaterow() - 1;
    }

    for (size_t i = 0; i < druzyna.getLiczbaBohaterow(); ++i) {
        float y = 115.0f + static_cast<float>(i) * 112.0f;
        Rectangle karta = {30, y, 610, 100};
        bool zaznaczony = (i == wybranySlotOboz);
        DrawRectangleRec(karta, zaznaczony ? Color{72, 88, 130, 255} : Color{44, 50, 70, 255});
        DrawRectangleLinesEx(karta, zaznaczony ? 4.0f : 2.0f, zaznaczony ? YELLOW : Color{110, 115, 140, 255});

        if (CheckCollisionPointRec(GetMousePosition(), karta) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            wybranySlotOboz = i;
        }

        const Postac& b = druzyna.getBohater(i);
        rysujSpriteLubPlaceholder(b.getIdSprite(), Rectangle{42, y + 10, 80, 80}, Color{50, 90, 75, 255});

        std::ostringstream oss;
        oss << b;
        rysujTekstZawijany(oss.str(), 135, static_cast<int>(y) + 12, 490, 18, WHITE);
        rysujPasek(Rectangle{135, y + 68, 260, 18}, b.getHp(), b.getMaxHp(), Color{60, 185, 85, 255}, Color{60, 30, 30, 255});
        rysujPasek(Rectangle{410, y + 68, 210, 18}, b.getExp(), b.getExpDoAwansu(), Color{70, 145, 235, 255}, Color{30, 40, 65, 255});
    }

    rysujTekst("Zamien zaznaczonego / dodaj klase:", 30, 458, 18, Color{200, 200, 215, 255});
    const char* skroty[7] = {"Woj", "Mag", "Zlo", "Kap", "Luc", "Gla", "Bar"};
    for (int k = 0; k < 7; ++k) {
        Rectangle btn = {30.0f + static_cast<float>(k) * 88.0f, 485.0f, 82.0f, 40.0f};
        if (rysujPrzycisk(btn, skroty[k], Color{52, 58, 82, 255}, Color{78, 88, 125, 255}, 18)) {
            try {
                if (druzyna.getLiczbaBohaterow() < Druzyna::MAX_ROZMIAR) {
                    druzyna.dodajBohatera(Druzyna::stworzBohatera(k + 1));
                    komunikatStatus = "Dodano nowego bohatera do druzyny.";
                } else {
                    druzyna.zamienBohateraWSkladzie(wybranySlotOboz, Druzyna::stworzBohatera(k + 1));
                    komunikatStatus = "Zamieniono klase wybranego bohatera.";
                }
                komunikatBlad.clear();
            } catch (const std::exception& e) {
                komunikatBlad = e.what();
            }
        }
    }

    if (rysujPrzycisk(Rectangle{30, 535, 195, 42}, "USUN BOHATERA", Color{135, 45, 45, 255}, Color{175, 60, 60, 255}, 18)) {
        try {
            druzyna.usunBohatera(wybranySlotOboz);
            komunikatStatus = "Usunieto bohatera ze skladu.";
            komunikatBlad.clear();
        } catch (const std::exception& e) {
            komunikatBlad = e.what();
        }
    }

    std::string napisOdp = "ODPOCZNIJ W OBOZIE (" + std::to_string(druzyna.getPozostaleOdpoczynki())
                         + "/" + std::to_string(Druzyna::MAX_ODPOCZYNKOW) + ")";
    if (rysujPrzycisk(Rectangle{235, 535, 405, 42}, napisOdp, Color{45, 115, 75, 255}, Color{60, 150, 95, 255}, 18)) {
        try {
            druzyna.odpocznijWObozie();
            komunikatStatus = "Cala druzyna odzyskala pelne zdrowie!";
            komunikatBlad.clear();
        } catch (const std::exception& e) {
            komunikatBlad = e.what();
        }
    }

    rysujTekst("EKWIPUNEK (kliknij, aby zaznaczyc):", 670, 82, 22, Color{240, 210, 120, 255});
    if (wybranyPrzedmiotOboz >= druzyna.getLiczbaPrzedmiotow() && druzyna.getLiczbaPrzedmiotow() > 0) {
        wybranyPrzedmiotOboz = druzyna.getLiczbaPrzedmiotow() - 1;
    }

    DrawRectangle(670, 115, 580, 260, Color{14, 16, 26, 255});
    DrawRectangleLinesEx(Rectangle{670, 115, 580, 260}, 3.0f, Color{200, 170, 90, 255});

    if (druzyna.getLiczbaPrzedmiotow() == 0) {
        rysujTekst("Ekwipunek jest pusty.", 690, 140, 20, GRAY);
    } else {
        for (size_t i = 0; i < druzyna.getLiczbaPrzedmiotow() && i < 5; ++i) {
            float y = 125.0f + static_cast<float>(i) * 48.0f;
            Rectangle wiersz = {680, y, 560, 42};
            bool zazn = (i == wybranyPrzedmiotOboz);
            DrawRectangleRec(wiersz, zazn ? Color{72, 88, 130, 255} : Color{36, 41, 60, 255});
            if (zazn) {
                DrawRectangleLinesEx(wiersz, 3.0f, YELLOW);
            }
            if (CheckCollisionPointRec(GetMousePosition(), wiersz) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                wybranyPrzedmiotOboz = i;
            }
            std::ostringstream oss;
            oss << druzyna.getPrzedmiot(i);
            rysujTekst(oss.str().c_str(), 692, static_cast<int>(y) + 11, 18, WHITE);
        }
    }

    std::string etykietaUlepsz = "ULEPSZ PRZEDMIOT";
    if (druzyna.getLiczbaPrzedmiotow() > 0) {
        const Przedmiot& wybrany = druzyna.getPrzedmiot(wybranyPrzedmiotOboz);
        if (wybrany.getPoziomUlepszenia() >= Przedmiot::MAX_POZIOM_ULEPSZENIA) {
            etykietaUlepsz = "MAKS. ULEPSZENIE";
        } else {
            std::string bonus;
            if (wybrany.getLeczenie() > 0) {
                bonus += "+" + std::to_string(BONUS_ULEPSZENIA_HP) + " HP";
            }
            if (wybrany.getObrazenia() > 0) {
                bonus += std::string(bonus.empty() ? "" : " ") + "+" + std::to_string(BONUS_ULEPSZENIA_DMG) + " DMG";
            }
            etykietaUlepsz = "ULEPSZ (" + bonus + ") " + std::to_string(wybrany.getPoziomUlepszenia())
                           + "/" + std::to_string(Przedmiot::MAX_POZIOM_ULEPSZENIA);
        }
    }
    if (rysujPrzycisk(Rectangle{670, 385, 285, 42}, etykietaUlepsz, Color{75, 95, 145, 255}, Color{95, 120, 180, 255}, 18)) {
        try {
            druzyna.ulepszPrzedmiot(wybranyPrzedmiotOboz, BONUS_ULEPSZENIA_HP, BONUS_ULEPSZENIA_DMG);
            komunikatStatus = "Ulepszono wybrany przedmiot!";
            komunikatBlad.clear();
        } catch (const std::exception& e) {
            komunikatBlad = e.what();
        }
    }

    if (rysujPrzycisk(Rectangle{965, 385, 285, 42}, "USUN PRZEDMIOT", Color{135, 45, 45, 255}, Color{175, 60, 60, 255}, 18)) {
        try {
            druzyna.usunPrzedmiot(wybranyPrzedmiotOboz);
            komunikatStatus = "Usunieto przedmiot z plecaka.";
            komunikatBlad.clear();
        } catch (const std::exception& e) {
            komunikatBlad = e.what();
        }
    }

    rysujTekst("Wpisz tekst z klawiatury (zmiana nazwy / wyszukiwanie):", 670, 442, 18, Color{200, 200, 215, 255});
    DrawRectangle(670, 468, 580, 40, Color{18, 20, 28, 255});
    DrawRectangleLinesEx(Rectangle{670, 468, 580, 40}, 2.0f, Color{120, 190, 255, 255});
    rysujTekst((buforTekstu + "_").c_str(), 682, 478, 20, WHITE);

    if (rysujPrzycisk(Rectangle{670, 518, 186, 42}, "ZMIEN NAZWE", Color{65, 80, 110, 255}, Color{85, 105, 145, 255}, 16)) {
        try {
            druzyna.zmienNazweBohatera(wybranySlotOboz, buforTekstu);
            komunikatStatus = "Zmieniono nazwe bohatera na: " + buforTekstu;
            komunikatBlad.clear();
            buforTekstu.clear();
        } catch (const std::exception& e) {
            komunikatBlad = e.what();
        }
    }

    if (rysujPrzycisk(Rectangle{866, 518, 186, 42}, "SZUKAJ BOHAT.", Color{65, 80, 110, 255}, Color{85, 105, 145, 255}, 16)) {
        Postac* znaleziony = druzyna.znajdzBohatera(buforTekstu);
        if (znaleziony != nullptr) {
            std::ostringstream oss;
            oss << "Znaleziono: " << *znaleziony;
            komunikatStatus = oss.str();
            komunikatBlad.clear();
        } else {
            komunikatBlad = "Nie znaleziono bohatera o nazwie: " + buforTekstu;
        }
    }

    if (rysujPrzycisk(Rectangle{1062, 518, 188, 42}, "SZUKAJ PRZEDM.", Color{65, 80, 110, 255}, Color{85, 105, 145, 255}, 16)) {
        Przedmiot* znaleziony = druzyna.znajdzPrzedmiot(buforTekstu);
        if (znaleziony != nullptr) {
            std::ostringstream oss;
            oss << "Znaleziono: " << *znaleziony;
            komunikatStatus = oss.str();
            komunikatBlad.clear();
        } else {
            komunikatBlad = "Nie znaleziono przedmiotu: " + buforTekstu;
        }
    }

    if (!komunikatBlad.empty()) {
        DrawRectangle(30, 590, 820, 44, Color{135, 35, 40, 255});
        rysujTekst(("Blad: " + komunikatBlad).c_str(), 45, 602, 18, WHITE);
    } else if (!komunikatStatus.empty()) {
        DrawRectangle(30, 590, 820, 44, Color{35, 52, 68, 255});
        rysujTekst(komunikatStatus.c_str(), 45, 602, 18, Color{210, 235, 255, 255});
    }

    std::string btnStart = "WYRUSZ NA ETAP " + std::to_string(aktualnyEtap) + " ->";
    if (rysujPrzycisk(Rectangle{870, 588, 380, 100}, btnStart, Color{45, 130, 70, 255}, Color{60, 165, 90, 255}, 24)) {
        try {
            if (druzyna.getLiczbaBohaterow() == 0) {
                throw std::runtime_error("Druzyna musi miec przynajmniej 1 bohatera!");
            }
            if (!druzyna.czyKtosZyje()) {
                throw std::runtime_error("Odpocznij w obozie, wszyscy bohaterowie sa pokonani!");
            }
            numerWalkiWEtapie = 1;
            uruchomLoading(opisEtapu(aktualnyEtap), 2.2f, EkranGry::WALKA);
        } catch (const std::exception& e) {
            komunikatBlad = e.what();
        }
    }
}

void GraGUI::aktualizujIRysujLoading() {
    czasLoading += GetFrameTime();

    ClearBackground(Color{14, 15, 22, 255});
    DrawRectangleLinesEx(Rectangle{60, 60, 1160, 600}, 4.0f, Color{190, 165, 105, 255});

    const char* tytul = "LADOWANIE ETAPU...";
    int szer = MeasureText(tytul, 40);
    rysujTekst(tytul, (1280 - szer) / 2, 150, 40, Color{240, 210, 120, 255});

    rysujTekstZawijany(tekstLoading, 140, 260, 1000, 26, WHITE);

    int postep = static_cast<int>((czasLoading / maxCzasLoading) * 100.0f);
    if (postep > 100) {
        postep = 100;
    }
    rysujPasek(Rectangle{190, 460, 900, 44}, postep, 100, Color{70, 185, 100, 255}, Color{35, 38, 52, 255});
    std::string procTxt = std::to_string(postep) + "%";
    rysujTekst(procTxt.c_str(), 615, 520, 26, WHITE);

    if (czasLoading >= maxCzasLoading) {
        ekran = nastepnyEkranPoLoading;
        if (ekran == EkranGry::WALKA) {
            try {
                rozpocznijKolejnaWalke();
            } catch (const std::exception& e) {
                komunikatBlad = e.what();
                ekran = EkranGry::OBOZ;
            }
        }
    }
}

void GraGUI::aktualizujIRysujWalke() {
    float dt = GetFrameTime();
    if (animAtakBohater > 0.0f) { animAtakBohater = std::max(0.0f, animAtakBohater - dt); }
    if (animObrazeniaBohater > 0.0f) { animObrazeniaBohater = std::max(0.0f, animObrazeniaBohater - dt); }
    if (animAtakWrog > 0.0f) { animAtakWrog = std::max(0.0f, animAtakWrog - dt); }
    if (animObrazeniaWrog > 0.0f) { animObrazeniaWrog = std::max(0.0f, animObrazeniaWrog - dt); }

    ClearBackground(kolorTlaEtapu(aktualnyEtap));

    auto itTlo = tekstury.find(nazwaTlaEtapu(aktualnyEtap));
    if (itTlo != tekstury.end()) {
        Texture2D tlo = itTlo->second;
        DrawTexturePro(
            tlo,
            Rectangle{0.0f, 0.0f, static_cast<float>(tlo.width), static_cast<float>(tlo.height)},
            Rectangle{0.0f, 0.0f, 1280.0f, 490.0f},
            Vector2{0.0f, 0.0f}, 0.0f, WHITE
        );
    } else {
        DrawRectangle(0, 360, 1280, 130, Color{15, 18, 22, 140});
    }

    DrawRectangle(0, 0, 1280, 56, Color{12, 14, 22, 220});
    std::string infoEtap = "ETAP " + std::to_string(aktualnyEtap) + "/4 | "
                         + (numerWalkiWEtapie == 1 ? "STARCIE 1/2" : "BOSS ETAPU")
                         + " | TURA " + std::to_string(aktualnaWalka->getNumerTury());
    rysujTekst(infoEtap.c_str(), 28, 16, 24, WHITE);

    std::string czasTxt = "SPEEDRUN: " + timer.getSformatowanyCzas();
    rysujTekst(czasTxt.c_str(), 965, 16, 26, Color{255, 220, 90, 255});

    const Postac& bohater = druzyna.getAktywnyBohater();
    const Przeciwnik& wrog = aktualnaWalka->getPrzeciwnik();

    float skokBoh = (animAtakBohater > 0.0f) ? std::sin((animAtakBohater / CZAS_ANIMACJI) * 3.14159f) : 0.0f;
    float drganieBoh = (animObrazeniaBohater > 0.0f) ? std::sin(animObrazeniaBohater * 60.0f) * 8.0f : 0.0f;
    Color tintBoh = (animObrazeniaBohater > 0.0f) ? Color{255, 70, 70, 255} : WHITE;
    Rectangle obszarBoh = {150.0f + skokBoh * 25.0f + drganieBoh, 220.0f - skokBoh * 42.0f, 220.0f, 240.0f};

    DrawEllipse(260, 454, 100.0f, 16.0f, Color{0, 0, 0, 120});
    rysujSpriteLubPlaceholder(bohater.getIdSprite(), obszarBoh, Color{45, 105, 75, 255}, tintBoh);
    DrawRectangle(40, 80, 420, 118, Color{18, 22, 34, 240});
    DrawRectangleLinesEx(Rectangle{40, 80, 420, 118}, 3.0f, Color{110, 170, 255, 255});
    std::string nagBoh = bohater.getNazwa() + " [" + bohater.getNazwaKlasy() + "] LVL " + std::to_string(bohater.getPoziom());
    rysujTekst(nagBoh.c_str(), 56, 92, 20, WHITE);
    rysujPasek(Rectangle{56, 122, 385, 24}, bohater.getHp(), bohater.getMaxHp(), Color{65, 195, 85, 255}, Color{75, 28, 28, 255});
    std::string hpBoh = "HP: " + std::to_string(bohater.getHp()) + "/" + std::to_string(bohater.getMaxHp());
    rysujTekst(hpBoh.c_str(), 64, 125, 18, WHITE);
    rysujPasek(Rectangle{56, 156, 385, 16}, bohater.getExp(), bohater.getExpDoAwansu(), Color{75, 150, 245, 255}, Color{30, 40, 65, 255});
    std::string expBoh = "EXP: " + std::to_string(bohater.getExp()) + "/" + std::to_string(bohater.getExpDoAwansu());
    rysujTekst(expBoh.c_str(), 56, 176, 15, Color{185, 215, 255, 255});

    float skokWrog = (animAtakWrog > 0.0f) ? std::sin((animAtakWrog / CZAS_ANIMACJI) * 3.14159f) : 0.0f;
    float drganieWrog = (animObrazeniaWrog > 0.0f) ? std::sin(animObrazeniaWrog * 60.0f) * 8.0f : 0.0f;
    Color tintWrog = (animObrazeniaWrog > 0.0f) ? Color{255, 70, 70, 255} : WHITE;
    Rectangle obszarWroga = wrog.czyBoss()
        ? Rectangle{830.0f - skokWrog * 25.0f + drganieWrog, 170.0f - skokWrog * 42.0f, 280.0f, 290.0f}
        : Rectangle{860.0f - skokWrog * 25.0f + drganieWrog, 220.0f - skokWrog * 42.0f, 220.0f, 240.0f};

    DrawEllipse(970, 454, wrog.czyBoss() ? 130.0f : 100.0f, 16.0f, Color{0, 0, 0, 120});
    rysujSpriteLubPlaceholder(wrog.getIdSprite(), obszarWroga, Color{125, 45, 50, 255}, tintWrog);
    DrawRectangle(820, 80, 420, 118, Color{28, 18, 24, 240});
    DrawRectangleLinesEx(Rectangle{820, 80, 420, 118}, 3.0f, wrog.czyBoss() ? GOLD : Color{255, 110, 100, 255});
    std::string nagWrog = wrog.getNazwa() + " [" + wrog.getNazwaKlasy() + "] LVL " + std::to_string(wrog.getPoziom());
    rysujTekst(nagWrog.c_str(), 836, 92, 20, wrog.czyBoss() ? GOLD : WHITE);
    rysujPasek(Rectangle{836, 122, 385, 24}, wrog.getHp(), wrog.getMaxHp(), Color{210, 55, 60, 255}, Color{65, 25, 25, 255});
    std::string hpWrog = "HP: " + std::to_string(wrog.getHp()) + "/" + std::to_string(wrog.getMaxHp());
    rysujTekst(hpWrog.c_str(), 844, 125, 18, WHITE);
    std::string infoWrog = "Atak: " + std::to_string(wrog.getSilaAtaku()) + " | Upor (perswazja): " + std::to_string(wrog.getUpor());
    rysujTekst(infoWrog.c_str(), 836, 160, 18, Color{235, 200, 195, 255});

    DrawRectangle(0, 490, 1280, 230, Color{18, 20, 30, 255});
    DrawRectangleRec(Rectangle{16, 502, 650, 204}, Color{8, 10, 18, 255});
    DrawRectangleLinesEx(Rectangle{16, 502, 650, 204}, 3.0f, Color{200, 170, 90, 255});
    rysujTekstZawijany(logWalki, 32, 518, 618, 21, WHITE);

    if (!komunikatBlad.empty()) {
        DrawRectangle(28, 656, 626, 38, Color{140, 32, 38, 255});
        rysujTekst(("Blad: " + komunikatBlad).c_str(), 40, 666, 18, WHITE);
    }

    DrawRectangleRec(Rectangle{682, 502, 582, 204}, Color{8, 10, 18, 255});
    DrawRectangleLinesEx(Rectangle{682, 502, 582, 204}, 3.0f, Color{120, 200, 140, 255});

    if (aktualnaWalka->czyZakonczona()) {
        timer.pauza();
        bool wygranaWalka = (aktualnaWalka->getStan() == StanWalki::WYGRANA_WALKA ||
                             aktualnaWalka->getStan() == StanWalki::WYGRANA_PERSWAZJA);
        std::string napis = wygranaWalka ? "ZWYCIESTWO! KONTYNUUJ ->" : "PORAZKA! ZOBACZ WYNIK ->";
        Color baz = wygranaWalka ? Color{45, 130, 70, 255} : Color{145, 40, 45, 255};
        Color naj = wygranaWalka ? Color{60, 165, 90, 255} : Color{185, 55, 60, 255};

        if (rysujPrzycisk(Rectangle{710, 565, 526, 80}, napis, baz, naj, 24)) {
            if (!wygranaWalka) {
                wygranaGra = false;
                ekran = EkranGry::KONIEC;
            } else {
                przyznajLupPoWalce();
                if (numerWalkiWEtapie == 1) {
                    numerWalkiWEtapie = 2;
                    uruchomLoading("Zblizasz sie do leza Bossa Etapu " + std::to_string(aktualnyEtap) + "! Przygotuj druzyne!", 2.0f, EkranGry::WALKA);
                } else if (aktualnyEtap < 4) {
                    aktualnyEtap++;
                    numerWalkiWEtapie = 1;
                    druzyna.resetujOdpoczynki();
                    komunikatStatus = "Pokonales bossa! Otrzymales lupy i dotarles do obozu.";
                    uruchomLoading("Etap ukonczony! Powrot do obozu na regeneracje i ulepszenia...", 1.8f, EkranGry::OBOZ);
                } else {
                    wygranaGra = true;
                    ekran = EkranGry::KONIEC;
                }
            }
        }
        return;
    }

    if (podmenuWalki == PodmenuWalki::GLOWNE) {
        if (rysujPrzycisk(Rectangle{700, 518, 265, 78}, "1. ATAK (3)", Color{150, 50, 45, 255}, Color{190, 68, 60, 255}, 22)) {
            komunikatBlad.clear();
            podmenuWalki = PodmenuWalki::ATAKI;
        }
        if (rysujPrzycisk(Rectangle{980, 518, 265, 78}, "2. PRZEDMIOT", Color{45, 110, 80, 255}, Color{60, 145, 105, 255}, 22)) {
            komunikatBlad.clear();
            podmenuWalki = PodmenuWalki::PRZEDMIOTY;
        }
        if (rysujPrzycisk(Rectangle{700, 610, 265, 78}, "3. ZMIANA", Color{55, 85, 140, 255}, Color{75, 115, 180, 255}, 22)) {
            komunikatBlad.clear();
            podmenuWalki = PodmenuWalki::ZMIANA_BOHATERA;
        }
        if (rysujPrzycisk(Rectangle{980, 610, 265, 78}, "4. PERSWAZJA", Color{125, 85, 35, 255}, Color{165, 115, 48, 255}, 22)) {
            try {
                logWalki = aktualnaWalka->akcjaPrzegadaj();
                if (logWalki.find("Perswazja nieudana!") != std::string::npos) {
                    animObrazeniaBohater = CZAS_ANIMACJI;
                }
                komunikatBlad.clear();
            } catch (const std::exception& e) {
                komunikatBlad = e.what();
            }
        }
    } else if (podmenuWalki == PodmenuWalki::ATAKI) {
        auto umiejetnosci = bohater.getUmiejetnosci();
        for (size_t i = 0; i < umiejetnosci.size() && i < 3; ++i) {
            float y = 514.0f + static_cast<float>(i) * 46.0f;
            bool odblokowana = bohater.getPoziom() >= umiejetnosci[i].wymaganyPoziom;
            std::string etykieta = std::to_string(i + 1) + ". " + umiejetnosci[i].nazwa + " [" + umiejetnosci[i].opis + "]";
            if (!odblokowana) {
                etykieta += " (LVL " + std::to_string(umiejetnosci[i].wymaganyPoziom) + ")";
            }
            Color baz = odblokowana ? Color{145, 48, 45, 255} : Color{55, 55, 65, 255};
            Color naj = odblokowana ? Color{185, 65, 60, 255} : Color{70, 70, 82, 255};
            if (rysujPrzycisk(Rectangle{700, y, 545, 40}, etykieta, baz, naj, 17)) {
                try {
                    int hpWrogPrzed = wrog.getHp();
                    logWalki = aktualnaWalka->akcjaAtak(i);
                    animAtakBohater = CZAS_ANIMACJI;
                    if (wrog.getHp() < hpWrogPrzed) {
                        animObrazeniaWrog = CZAS_ANIMACJI;
                    }
                    if (aktualnaWalka->getStan() != StanWalki::WYGRANA_WALKA &&
                        aktualnaWalka->getStan() != StanWalki::WYGRANA_PERSWAZJA) {
                        animAtakWrog = CZAS_ANIMACJI;
                        if (logWalki.find("wykonuje unik!") == std::string::npos) {
                            animObrazeniaBohater = CZAS_ANIMACJI;
                        }
                    }
                    komunikatBlad.clear();
                    podmenuWalki = PodmenuWalki::GLOWNE;
                    break;
                } catch (const std::exception& e) {
                    komunikatBlad = e.what();
                }
            }
        }
        if (rysujPrzycisk(Rectangle{1090, 656, 155, 38}, "WSTECZ", Color{85, 85, 95, 255}, Color{115, 115, 130, 255}, 18)) {
            podmenuWalki = PodmenuWalki::GLOWNE;
        }
    } else if (podmenuWalki == PodmenuWalki::PRZEDMIOTY) {
        if (druzyna.getLiczbaPrzedmiotow() == 0) {
            rysujTekst("Brak przedmiotow w ekwipunku!", 710, 545, 22, Color{220, 180, 180, 255});
        } else {
            for (size_t i = 0; i < druzyna.getLiczbaPrzedmiotow() && i < 3; ++i) {
                float y = 514.0f + static_cast<float>(i) * 46.0f;
                std::ostringstream oss;
                oss << druzyna.getPrzedmiot(i);
                if (rysujPrzycisk(Rectangle{700, y, 545, 40}, oss.str(), Color{48, 82, 68, 255}, Color{65, 115, 92, 255}, 17)) {
                    try {
                        int hpWrogPrzed = wrog.getHp();
                        logWalki = aktualnaWalka->akcjaUzyjPrzedmiotu(i);
                        if (wrog.getHp() < hpWrogPrzed) {
                            animAtakBohater = CZAS_ANIMACJI;
                            animObrazeniaWrog = CZAS_ANIMACJI;
                        }
                        if (aktualnaWalka->getStan() != StanWalki::WYGRANA_WALKA &&
                            aktualnaWalka->getStan() != StanWalki::WYGRANA_PERSWAZJA) {
                            animAtakWrog = CZAS_ANIMACJI;
                            if (logWalki.find("wykonuje unik!") == std::string::npos) {
                                animObrazeniaBohater = CZAS_ANIMACJI;
                            }
                        }
                        komunikatBlad.clear();
                        podmenuWalki = PodmenuWalki::GLOWNE;
                        break;
                    } catch (const std::exception& e) {
                        komunikatBlad = e.what();
                    }
                }
            }
        }
        if (rysujPrzycisk(Rectangle{1090, 656, 155, 38}, "WSTECZ", Color{85, 85, 95, 255}, Color{115, 115, 130, 255}, 18)) {
            podmenuWalki = PodmenuWalki::GLOWNE;
        }
    } else if (podmenuWalki == PodmenuWalki::ZMIANA_BOHATERA) {
        for (size_t i = 0; i < druzyna.getLiczbaBohaterow(); ++i) {
            float y = 514.0f + static_cast<float>(i) * 46.0f;
            const Postac& b = druzyna.getBohater(i);
            std::string opis = b.getNazwa() + " [" + b.getNazwaKlasy() + "] HP: "
                             + std::to_string(b.getHp()) + "/" + std::to_string(b.getMaxHp());
            if (i == druzyna.getAktywnyIndeks()) {
                opis += " (AKTYWNY)";
            }
            if (rysujPrzycisk(Rectangle{700, y, 545, 40}, opis, Color{48, 68, 108, 255}, Color{68, 95, 148, 255}, 17)) {
                try {
                    logWalki = aktualnaWalka->akcjaZmianaBohatera(i);
                    animAtakWrog = CZAS_ANIMACJI;
                    if (logWalki.find("wykonuje unik!") == std::string::npos) {
                        animObrazeniaBohater = CZAS_ANIMACJI;
                    }
                    komunikatBlad.clear();
                    podmenuWalki = PodmenuWalki::GLOWNE;
                    break;
                } catch (const std::exception& e) {
                    komunikatBlad = e.what();
                }
            }
        }
        if (rysujPrzycisk(Rectangle{1090, 656, 155, 38}, "WSTECZ", Color{85, 85, 95, 255}, Color{115, 115, 130, 255}, 18)) {
            podmenuWalki = PodmenuWalki::GLOWNE;
        }
    }
}

void GraGUI::aktualizujIRysujKoniec() {
    ClearBackground(wygranaGra ? Color{18, 36, 24, 255} : Color{38, 16, 20, 255});
    DrawRectangleLinesEx(Rectangle{50, 50, 1180, 620}, 4.0f, wygranaGra ? GOLD : RED);

    const char* tytul = wygranaGra ? "ZWYCIESTWO! SLAVEMENTE WESOLKOV POKONANY!" : "PORAZKA! DRUZYNA POLEGLA";
    int szer = MeasureText(tytul, 38);
    rysujTekst(tytul, (1280 - szer) / 2, 110, 38, wygranaGra ? GOLD : Color{255, 110, 110, 255});

    std::string czasTxt = "CZAS SPEEDRUNU (IGT): " + timer.getSformatowanyCzas();
    int szerCzasu = MeasureText(czasTxt.c_str(), 32);
    rysujTekst(czasTxt.c_str(), (1280 - szerCzasu) / 2, 190, 32, Color{130, 230, 255, 255});

    rysujTekst("STAN KONCOWY DRUZYNY:", 200, 270, 24, WHITE);
    for (size_t i = 0; i < druzyna.getLiczbaBohaterow(); ++i) {
        std::ostringstream oss;
        oss << (i + 1) << ". " << druzyna.getBohater(i);
        rysujTekst(oss.str().c_str(), 200, 315 + static_cast<int>(i) * 42, 22, Color{225, 225, 235, 255});
    }

    if (rysujPrzycisk(Rectangle{440, 510, 400, 75}, "ZAGRAJ PONOWNIE", Color{45, 120, 70, 255}, Color{60, 155, 90, 255}, 24)) {
        resetujGre();
        ekran = EkranGry::WYBOR_DRUZYNY;
    }

    const char* autorTxt = "Projekt i kod: https://github.com/sknmsth";
    int szerAutor = MeasureText(autorTxt, 18);
    rysujTekst(autorTxt, (1280 - szerAutor) / 2, 608, 18, Color{190, 195, 215, 255});

    const char* grafikTxt = "Grafika bohaterow: @izode3 (Twitter/X)";
    int szerGrafik = MeasureText(grafikTxt, 18);
    rysujTekst(grafikTxt, (1280 - szerGrafik) / 2, 634, 18, Color{190, 195, 215, 255});
}

void GraGUI::uruchom() {
    InitWindow(1280, 720, "Siedziba Zarazy - RPG");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    wczytajWszystkieTekstury();

    try {
        while (!WindowShouldClose() && !zamknijGre) {
            BeginDrawing();
            switch (ekran) {
                case EkranGry::MENU_GLOWNE:
                    aktualizujIRysujMenu();
                    break;
                case EkranGry::WYBOR_DRUZYNY:
                    aktualizujIRysujWyborDruzyny();
                    break;
                case EkranGry::OBOZ:
                    aktualizujIRysujOboz();
                    break;
                case EkranGry::LOADING:
                    aktualizujIRysujLoading();
                    break;
                case EkranGry::WALKA:
                    aktualizujIRysujWalke();
                    break;
                case EkranGry::KONIEC:
                    aktualizujIRysujKoniec();
                    break;
            }
            EndDrawing();
        }
    } catch (...) {
        zwolnijTekstury();
        CloseWindow();
        throw;
    }

    zwolnijTekstury();
    CloseWindow();
}