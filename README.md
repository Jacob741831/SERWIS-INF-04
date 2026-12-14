# SERWIS-INF-04
## TO DO LISTA - co powtórzyć sobie na sprawdzian 

1.dodajZlecenie(...) - generowanie numeru z uzupełnieniem zer, dodanie do wektora setw(3) << setfill('0')
2.wyswietlWszystkie() - wyświetlanie info z wektora 
3.poprawa kodu main() i ogólnie:
 - przy wyborach z wybierz usługi i metod 
 - Ogólna walidacja przy dodajZlecenie cin.ignore(numeric_limits<streamsize>::max(), '\n');, cin.clear();
4.o co chodziło z const i innymi typami przy metodzie
5.wyswietlanieInformacji, pobierzLinieDoRaportu (fixed setprecision(2)) (czyFirma ? "Tak" : "Nie")
6.pobierz raport - nowa petla
```cpp
        for (const auto& zlecenie : listaZlecen)
        {
            plik << zlecenie.pobierzLinieDoRaportu() << endl;
        }
```  
7.Komentarze

## Najważniejsze wytłumaczenia:

	cin.ignore(numeric_limits<streamsize>::max(), '\n'); - by nie zostawiał znaku enter w 	buforze przy getlie() \n

	cin.clear(); - gdy uzytkownik wpisuje nie prawidlowy typ danych

	setw(3) << setfill('0')
	setw(3) – ustawia minimalną szerokość liczby na 3 znaki.
	setfill('0') – uzupełnia brakujące miejsca zerami.
	licznikZlecen – przechowuje kolejny numer zlecenia.

