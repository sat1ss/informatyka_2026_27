# Dokumentacja
Samodzielność pracy: Kod został napisany w całości ręcznie przeze mnie, AI jedynie pomagało mi wykrywać błędy i tłumaczyć, co i dlaczego nie działa, co następnie było przeze mnie poprawiane. Jedyny fragment napisany przez AI jest w pełni oznaczony, dotyczy to grafiki balonu, która zastępowała poprzedni prostokąt. Program bez tego był również w pełni funkcjonalny, ale dobrze wykonany model ulepsza intuicyjność celu aplikacji. 
#### Do potwierdzenia samodzielności można prześledzić commity na GitHubie, które były robione progresywnie w trakcie wykonywania pracy


### W tym pliku omówię, jak spełnione zostało każde kryterium w tym projekcie:
  - Modelowanie: każda z rzeczy to osobna klasa, np. Balloon, Engine, Terrain, Wind, WindStreak
  - Modułowość: main.cpp uruchamia Window, które zarządza oknem, a za grę odpowiada Game. Logika jest maksymalnie oddzielona od rysowania, np. WindStreak.h i WindStreakView.h
  - Hermetyzacja: do przechowywania zmiennych klas używano pól prywatnych, do uzyskiwania wartości stosowano gettery const, w wielu miejscach w kodzie ograniczane są zakresy zmiennych do pożądanych wartości, np. setThrottle, czy nawet ładowanie zapisu z pliku.
  - Dynamiczna obsługa obiektów: WindStreak są w std::vector w klasie Game. Nowa powstaje co 0.1s, żyje 2s, następnie jest usuwana przez remove_if i erase, pamięcią zarządza std::vector, więc nie potrzeba new i delete.
  - Testowalność: klasy logiki nie "znają" SFML. Dwa testy udowadniają znajomość i umiejętność pisania testów ctest. Zgodnie z ustaleniem z prowadzącym dwa testy wystarczą, żeby pokazać znajomość tej techniki.
  - Rozszerzalność: wprowadzanie nowych funkcjonalności jest proste w tak zorganizowanym kodzie, przykładowo dodanie wiatru było proste, nie wymagało przebudowy programu, Balloon dostaje tylko liczbę.
