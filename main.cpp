#include <iostream>  // Wyswietlanie i pobieranie danych
#include <string>    // Obsluga tekstu typu string
#include <vector>    // Przechowywanie wielu obiektow
#include <fstream>   // Obsluga plikow
#include <iomanip>   // Formatowanie liczb
#include <limits>    // Maksymalne wartosci typow danych
#include <sstream>   // Tworzenie tekstu za pomoca strumienia

using namespace std;


// =====================================================
// KLASA ZLECENIESERWISOWE
// Reprezentuje pojedyncze zlecenie naprawy sprzetu.
// =====================================================

class ZlecenieSerwisowe
{
private:

    // Numer identyfikacyjny zlecenia, np. ZLEC/2026/001
    string numerZlecenia;

    // Nazwa klienta lub firmy
    string klient;

    // Model przyjetego sprzetu komputerowego
    string modelSprzetu;

    // Informacja, czy klient jest firma (true = tak, false = nie)
    bool czyFirma;

    // Priorytet zlecenia: 1 - Standard, 2 - Pilny, 3 - Ekspres
    int priorytet;

    // Suma cen wybranych uslug przed naliczeniem rabatu i doplaty
    double kosztBazowy;


public:

    // Konstruktor parametryczny.
    // Inicjalizuje wszystkie prywatne pola klasy.
    //
    // Parametry:
    // numer - numer identyfikacyjny zlecenia
    // nazwaKlienta - nazwa klienta
    // model - model sprzetu
    // firma - informacja, czy klient jest firma
    // prio - wybrany priorytet
    // koszt - koszt bazowy wybranych uslug

    ZlecenieSerwisowe(string numer, string nazwaKlienta, string model,
                      bool firma, int prio, double koszt)
    {
        numerZlecenia = numer;       // Przypisanie numeru zlecenia
        klient = nazwaKlienta;       // Przypisanie nazwy klienta
        modelSprzetu = model;        // Przypisanie modelu sprzetu
        czyFirma = firma;            // Przypisanie informacji o firmie
        priorytet = prio;            // Przypisanie priorytetu
        kosztBazowy = koszt;         // Przypisanie kosztu bazowego
    }


    // Metoda obliczKosztKoncowy()
    // Oblicza koncowa cene zlecenia, uwzgledniajac priorytet i rabat.
    //
    // const - metoda nie zmienia danych obiektu.
    // double - zwraca obliczona kwote koncowa.

    double obliczKosztKoncowy() const
    {
        // Zmienna lokalna przechowujaca aktualnie obliczany koszt.
        // Na poczatku jest rowna kosztowi bazowemu.
        double wynik = kosztBazowy;

        // Priorytet pilny oznacza doplate 20%.
        if (priorytet == 2)
        {
            wynik *= 1.2;
        }

        // Priorytet ekspres oznacza doplate 50%.
        else if (priorytet == 3)
        {
            wynik *= 1.5;
        }

        // Klient firmowy otrzymuje rabat w wysokosci 10%.
        if (czyFirma == true)
        {
            wynik *= 0.9;
        }

        // Zwrocenie obliczonego kosztu koncowego.
        return wynik;
    }


    // Metoda wyswietlInformacje()
    // Wyswietla wszystkie dane dotyczace zlecenia.
    //
    // void - metoda niczego nie zwraca.
    // const - metoda nie zmienia danych obiektu.

    void wyswietlInformacje() const
    {
        // Ustawienie wyswietlania liczb z dwoma miejscami po przecinku.
        cout << fixed << setprecision(2);

        // Wyswietlanie podstawowych informacji o zleceniu.
        cout << "\nNumer zlecenia: " << numerZlecenia << endl;
        cout << "Klient: " << klient << endl;
        cout << "Model sprzetu: " << modelSprzetu << endl;

        // Operator warunkowy: true oznacza "Tak", false oznacza "Nie".
        cout << "Klient firmowy: " << (czyFirma ? "Tak" : "Nie") << endl;

        // Wyswietlanie nazwy wybranego priorytetu.
        cout << "Priorytet: ";

        if (priorytet == 1)
            cout << "Standard";

        else if (priorytet == 2)
            cout << "Pilny";

        else
            cout << "Ekspres";

        cout << endl;

        // Wyswietlenie kosztu bazowego.
        cout << "Koszt bazowy: " << kosztBazowy << " zl" << endl;

        // Wywolanie metody obliczajacej koszt koncowy.
        cout << "Koszt koncowy: " << obliczKosztKoncowy() << " zl" << endl;

        cout << "-----------------------------------" << endl;
    }


    // Metoda pobierzLinieDoRaportu()
    // Przygotowuje dane zlecenia w postaci jednego wiersza tekstu.
    //
    // string - zwraca tekst przeznaczony do zapisania w pliku.
    // const - metoda nie zmienia danych obiektu.

    string pobierzLinieDoRaportu() const
    {
        // Utworzenie strumienia tekstowego do przygotowania raportu.
        stringstream raport;

        // Ustawienie dwoch miejsc po przecinku.
        raport << fixed << setprecision(2);

        // Laczenie danych zlecenia.
        // Srednik oddziela poszczegolne informacje.
        raport << numerZlecenia << ";"
               << klient << ";"
               << modelSprzetu << ";"
               << (czyFirma ? "Tak" : "Nie") << ";"
               << priorytet << ";"
               << kosztBazowy << ";"
               << obliczKosztKoncowy();

        // Zamiana strumienia na tekst i zwrocenie wyniku.
        return raport.str();
    }
};


// =====================================================
// KLASA MENADZERSERWISU
// Zarzadza wszystkimi zleceniami serwisowymi.
// =====================================================

class MenadzerSerwisu
{
private:

    // Wektor przechowujacy wszystkie utworzone zlecenia.
    // Kazdy element jest obiektem klasy ZlecenieSerwisowe.
    vector<ZlecenieSerwisowe> listaZlecen;

    // Licznik wykorzystywany do automatycznego generowania numerow zlecen.
    int licznikZlecen;


public:

    // Konstruktor klasy MenadzerSerwisu.
    // Ustawia poczatkowa wartosc licznika zlecen na 1.

    MenadzerSerwisu()
    {
        licznikZlecen = 1;
    }


    // Metoda dodajZlecenie()
    // Pobiera dane od uzytkownika, oblicza koszt uslug,
    // tworzy nowe zlecenie i dodaje je do wektora.
    //
    // void - metoda niczego nie zwraca.
    // Nie posiada parametrow, poniewaz dane pobiera od uzytkownika.

    void dodajZlecenie()
    {
        // Zmienna przechowujaca nazwe klienta.
        string klient;

        // Zmienna przechowujaca model przyjetego sprzetu.
        string modelSprzetu;

        // Zmienna okreslajaca, czy klient jest firma.
        // 1 - tak, 0 - nie.
        int firma;

        // Zmienna przechowujaca wybrany priorytet.
        // 1 - Standard, 2 - Pilny, 3 - Ekspres.
        int priorytet;

        // Zmienna przechowujaca numer wybranej uslugi.
        int wyborUslugi;

        // Suma cen wybranych uslug.
        // Poczatkowa wartosc wynosi 0.
        double kosztBazowy = 0;


        // Usuwa pozostaly znak Enter z bufora po wczesniejszym cin.
        // Jest potrzebne, aby getline() poprawnie pobralo nazwe klienta.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');


        // Pobieranie nazwy klienta.
        // getline() pozwala wpisywac tekst zawierajacy spacje.
        cout << "\nPodaj nazwe klienta: ";
        getline(cin, klient);

        // Pobieranie modelu sprzetu.
        cout << "Podaj model sprzetu: ";
        getline(cin, modelSprzetu);


        // WALIDACJA INFORMACJI O FIRMIE.
        // Uzytkownik moze wpisac tylko 0 albo 1.

        do
        {
            cout << "Czy klient jest firma? (1 - Tak, 0 - Nie): ";

            // Sprawdzenie, czy uzytkownik wpisal poprawna liczbe.
            if (!(cin >> firma))
            {
                // Usuwa stan bledu strumienia cin.
                cin.clear();

                // Usuwa bledny tekst z bufora do momentu napotkania Entera.
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                // Ustawia wartosc niepoprawna, aby powtorzyc pytanie.
                firma = -1;
            }

        // Powtarza pytanie, dopoki wartosc nie bedzie rowna 0 lub 1.
        } while (firma != 0 && firma != 1);


        // WALIDACJA PRIORYTETU.
        // Dozwolone wartosci to 1, 2 oraz 3.

        do
        {
            cout << "Wybierz priorytet (1 - Standard, 2 - Pilny, 3 - Ekspres): ";

            // Sprawdzenie, czy uzytkownik wpisal liczbe.
            if (!(cin >> priorytet))
            {
                // Usuniecie stanu bledu cin.
                cin.clear();

                // Usuniecie niepoprawnych znakow z bufora.
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                // Ustawienie wartosci spoza dozwolonego zakresu.
                priorytet = 0;
            }

        // Powtarza pytanie, dopoki priorytet nie bedzie od 1 do 3.
        } while (priorytet < 1 || priorytet > 3);

        // =====================================================
        // WYBIERANIE USLUG
        // Uzytkownik moze wybrac kilka uslug z cennika.
        // =====================================================

        cout << "\nWybierz uslugi (wpisz numer, 0 aby zakonczyc):\n";

        // Wyswietlenie dostepnych uslug i ich cen.
        cout << "[1] Czyszczenie ukladu chlodzenia - 80.00 zl\n";
        cout << "[2] Instalacja systemu - 120.00 zl\n";
        cout << "[3] Odzyskiwanie danych - 200.00 zl\n";
        cout << "[4] Diagnostyka podzespolow - 50.00 zl\n";

        // Zmienna logiczna sprawdzajaca, czy wybrano przynajmniej jedna usluge.
        // false oznacza, ze jeszcze nie wybrano zadnej uslugi.
        bool wybranoUsluge = false;

        do
        {
            cout << "Wybor: ";

            // Sprawdzenie, czy uzytkownik wpisal liczbe.
            if (!(cin >> wyborUslugi))
            {
                // Usuniecie stanu bledu strumienia cin.
                cin.clear();

                // Usuniecie niepoprawnych znakow z bufora do momentu Entera.
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                // Pominiecie reszty aktualnego obiegu petli.
                continue;
            }

            // Sprawdzenie numeru wybranej uslugi.
            switch (wyborUslugi)
            {
                case 1:

                    // Dodanie 80 zl do kosztu bazowego.
                    kosztBazowy += 80;

                    // Oznaczenie, ze wybrano przynajmniej jedna usluge.
                    wybranoUsluge = true;
                    break;

                case 2:

                    // Dodanie 120 zl do kosztu bazowego.
                    kosztBazowy += 120;
                    wybranoUsluge = true;
                    break;

                case 3:

                    // Dodanie 200 zl do kosztu bazowego.
                    kosztBazowy += 200;
                    wybranoUsluge = true;
                    break;

                case 4:

                    // Dodanie 50 zl do kosztu bazowego.
                    kosztBazowy += 50;
                    wybranoUsluge = true;
                    break;

                case 0:

                    // Uzytkownik moze zakonczyc wybieranie tylko wtedy,
                    // gdy wczesniej wybral przynajmniej jedna usluge.
                    if (!wybranoUsluge)
                    {
                        cout << "Musisz wybrac przynajmniej jedna usluge!\n";
                    }
                    break;

                default:

                    // Komunikat wyswietlany po wpisaniu numeru spoza zakresu 0-4.
                    cout << "Niepoprawny numer uslugi!\n";
                    break;
            }

        // Petla dziala, dopoki uzytkownik nie wpisze 0 po wybraniu uslugi.
        } while (wyborUslugi != 0 || !wybranoUsluge);


        // =====================================================
        // GENEROWANIE NUMERU ZLECENIA
        // =====================================================

        // Utworzenie strumienia tekstowego do zbudowania numeru zlecenia.
        stringstream numer;

        // Zbudowanie numeru w formacie ZLEC/2026/001.
        //
        // setw(3) - ustawia minimalna szerokosc liczby na 3 znaki.
        // setfill('0') - uzupelnia brakujace miejsca zerami.
        // licznikZlecen - przechowuje kolejny numer zlecenia.
        numer << "ZLEC/2026/"
              << setw(3) << setfill('0')
              << licznikZlecen;


        // =====================================================
        // TWORZENIE NOWEGO OBIEKTU ZLECENIA
        // =====================================================

        // Utworzenie obiektu klasy ZlecenieSerwisowe.
        // Konstruktor otrzymuje wszystkie dane potrzebne do utworzenia zlecenia.
        ZlecenieSerwisowe noweZlecenie(
            numer.str(),      // Wygenerowany numer zlecenia zamieniony na tekst.
            klient,           // Nazwa klienta.
            modelSprzetu,     // Model przyjetego sprzetu.
            firma == 1,       // Zamiana wartosci 1/0 na true/false.
            priorytet,        // Wybrany priorytet zlecenia.
            kosztBazowy       // Suma cen wybranych uslug.
        );

        // Dodanie nowego obiektu na koniec wektora listaZlecen.
        listaZlecen.push_back(noweZlecenie);

        // Zwiekszenie licznika o 1, aby nastepne zlecenie mialo kolejny numer.
        licznikZlecen++;

        // Ustawienie wyswietlania kwot z dwoma miejscami po przecinku.
        cout << fixed << setprecision(2);

        // Wyswietlenie informacji o poprawnym dodaniu zlecenia.
        cout << "\nDodano zlecenie!\n";

        // Wyswietlenie wygenerowanego numeru zlecenia.
        cout << "Numer: " << numer.str() << endl;

        // Wywolanie metody obliczajacej koszt koncowy i wyswietlenie wyniku.
        cout << "Koszt koncowy: "
             << noweZlecenie.obliczKosztKoncowy()
             << " zl\n";
    }


    // =====================================================
    // METODA WYSWIETLWSZYSTKIE()
    // Wyswietla wszystkie zlecenia zapisane w wektorze.
    // =====================================================
    //
    // void - metoda niczego nie zwraca.
    // const - metoda nie zmienia zawartosci wektora.

    void wyswietlWszystkie() const
    {
        // Sprawdzenie, czy wektor nie zawiera zadnych zlecen.
        if (listaZlecen.empty())
        {
            cout << "\nBrak zapisanych zlecen!\n";

            // return konczy wykonywanie metody,
            // poniewaz nie ma zadnych zlecen do wyswietlenia.
            return;
        }

        cout << "\n========== LISTA ZLECEN ==========\n";

        // Petla przechodzi przez wszystkie elementy wektora.
        //
        // zlecenie - aktualnie pobrany obiekt z wektora.
        // const auto& - odwolanie do obiektu bez kopiowania
        // i bez mozliwosci zmieniania jego danych.

        for (const auto& zlecenie : listaZlecen)
        {
            // Wywolanie metody wyswietlajacej dane pojedynczego zlecenia.
            zlecenie.wyswietlInformacje();
        }
    }


    // =====================================================
    // METODA ZAPISZRAPORTDOPLIKU()
    // Zapisuje wszystkie zlecenia do pliku tekstowego.
    // =====================================================
    //
    // bool - metoda zwraca true lub false.
    // true oznacza powodzenie operacji.
    // false oznacza blad.
    // const - metoda nie zmienia danych przechowywanych w wektorze.

    bool zapiszRaportDoPliku() const
    {
        // Otwarcie pliku raport_konsola.txt w trybie zapisu.
        // ofstream sluzy do zapisywania danych w plikach.
        ofstream plik("raport_konsola.txt");

        // Sprawdzenie, czy plik zostal poprawnie otwarty.
        if (!plik.is_open())
        {
            cout << "Blad podczas otwierania pliku!\n";

            // Zwrocenie false oznacza, ze nie udalo sie otworzyc pliku.
            return false;
        }

        // Zapisanie naglowka raportu do pliku.
        plik << "RAPORT ZLECEN SERWISOWYCH\n";
        plik << "========================================\n";

        // Przejscie przez wszystkie obiekty przechowywane w wektorze.
        for (const auto& zlecenie : listaZlecen)
        {
            // Pobranie danych pojedynczego zlecenia
            // i zapisanie ich w pliku jako jeden wiersz.
            plik << zlecenie.pobierzLinieDoRaportu() << endl;
        }

        // Zamkniecie pliku po zakonczeniu zapisu.
        plik.close();

        cout << "Raport zostal zapisany do pliku raport_konsola.txt\n";

        // Zwrocenie true oznacza poprawne zakonczenie operacji.
        return true;
    }
};


// =====================================================
// FUNKCJA GLOWNA PROGRAMU - main()
// Odpowiada za wyswietlanie menu i obsluge wyborow.
// =====================================================

int main()
{
    // Utworzenie obiektu klasy MenadzerSerwisu.
    // Obiekt bedzie zarzadzal wszystkimi zleceniami.
    MenadzerSerwisu serwis;

    // Zmienna przechowujaca numer opcji wybranej przez uzytkownika.
    int wybor;

    // Petla do-while wykonuje menu przynajmniej jeden raz.
    do
    {
        // Wyswietlenie menu glownego programu.
        cout << "\n=== SYSTEM OBSLUGI SERWISU IT (INF.04) ===\n";

        cout << "1. Dodaj nowe zlecenie\n";
        cout << "2. Wyswietl liste zlecen\n";
        cout << "3. Eksportuj raport do pliku\n";
        cout << "0. Wyjscie\n";

        cout << "\nWybierz opcje: ";

        // Pobranie liczby wpisanej przez uzytkownika.
        // ! przed cin sprawdza, czy wystapil blad odczytu.
        if (!(cin >> wybor))
        {
            // Usuniecie stanu bledu, np. po wpisaniu liter zamiast liczby.
            cin.clear();

            // Usuniecie niepoprawnych znakow z bufora wejściowego.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Podaj poprawna liczbe!\n";

            // Pominiecie reszty instrukcji i powrot na poczatek petli.
            continue;
        }

        // Sprawdzenie, jaka opcje menu wybral uzytkownik.
        switch (wybor)
        {
            case 1:

                // Wywolanie metody dodajacej nowe zlecenie do systemu.
                serwis.dodajZlecenie();
                break;

            case 2:

                // Wywolanie metody wyswietlajacej wszystkie zlecenia.
                serwis.wyswietlWszystkie();
                break;

            case 3:

                // Wywolanie metody zapisujacej raport do pliku tekstowego.
                serwis.zapiszRaportDoPliku();
                break;

            case 0:

                // Komunikat o zakonczeniu dzialania programu.
                cout << "Koniec programu.\n";
                break;

            default:

                // Komunikat po wpisaniu nieistniejacej opcji menu.
                cout << "Niepoprawna opcja menu!\n";
                break;
        }

    // Powtarzanie menu, dopoki uzytkownik nie wybierze 0.
    } while (wybor != 0);

    // Zwrocenie 0 oznacza poprawne zakonczenie programu.
    return 0;
}
