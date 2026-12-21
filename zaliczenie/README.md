# Lądowanie balonem

## Cel gry

Wylądować balonem na niebieskiej platformie z odpowiednią prędkością pomimo wiejącego wiatru zanim skończy się paliwo. Dodatkowo gra obsługuje zapis do pliku, który odbywa się za pomocą klawisza według instrukcji.

## Udane lądowanie

- prędkość pionowa poniżej 2 m/s
- prędkość pozioma poniżej 1 m/s
- balon w całości nad platformą

## Menu

Menu składa się z 4 opcji:

- **Nowa gra** - jak wskazuje nazwa tworzona jest nowa gra z domyślnymi wartościami
- **Wczytaj grę** - wczytuje grę z uprzednio zapisanego pliku, gdy taki plik nie istnieje nic się nie dzieje
- **Instrukcja** - wyświetla informacje przydatne podczas gry, takie jak sterowanie, warunki udanego lądowania
- **Wyjście** - zamyka grę, ale zapis dalej znajduje się w pliku

## Sterowanie

| Klawisz | Działanie |
|---|---|
| W / strzałka w górę | silnik główny |
| A / strzałka w lewo | lot w lewo |
| D / strzałka w prawo | lot w prawo |
| Z | zapis stanu gry do pliku |
| P | przełącznik sterownika PID |
| Esc | powrót do menu |

## Kompilacja i uruchomienie

Używam Linuksa, więc instrukcja jest przygotowana dla tego systemu. Gdy znajdujemy się w głównym folderze projektu wykonujemy następujące kroki po upewnieniu się, że mamy dostępne CMake 3.28+, kompilator C++17 i internet przy pierwszym budowaniu (pobieranie SFML).

```bash
cmake -B build
cmake --build build
./build/sfml-app
```
