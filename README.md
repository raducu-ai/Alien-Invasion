# Alien-Invasion

 **Platformă:** Proiect dezvoltat și testat pe Windows.

## INSTRUCȚIUNI IMPORTANTE DE INSTALARE

Pentru ca proiectul să poată fi compilat și rulat corect, **este obligatoriu să dezarhivezi librăriile SDL incluse**.

1. Clonează sau descarcă acest repository pe calculatorul tău.
2. **DEZARHIVAREA:** În interiorul proiectului vei găsi o arhivă cu fișierele SDL . **Trebuie să dezarhivezi acest fișier!**
3. **REGULA:** Folderul rezultat în urma dezarhivării (care conține folderele `include` și `lib`) **TREBUIE SĂ RĂMÂNĂ ÎN FOLDERUL PRINCIPAL AL PROIECTULUI**. Nu îl muta în altă parte, altfel compilatorul nu va găsi biblioteca SDL.
4. Asigură-te că fișierele imagine și fișierul `.dll`  se află în același folder cu executabilul jocului (`joc.exe`).


## Cum se joacă (Controale)

W, A, S, D sau Săgeți - Mișcarea navei pe ecran.
SPACE, Z sau Click Stânga (Mouse) - Trage cu arma.
Meniu: Poți introduce numele tău de la tastatură și folosi mouse-ul pentru a da click pe butoanele din meniu.
ESC - Ieșire din joc.


## Compilare din Terminal (Pentru Developeri)

Dacă vrei să modifici codul sursă (`main.cpp`) și să recompilezi jocul, deschide terminalul în folderul principal al proiectului și rulează comanda de mai jos (presupunând că folosești GCC/MinGW pe Windows):

```bash
  g++ main.cpp -o joc.exe -I "SDL2-2.30.12/i686-w64-mingw32/include" -L "SDL2-2.30.12/i686-w64-mingw32/lib" -lmingw32 -lSDL2main -lSDL2 -mwindows

Iar pentru a rula jocul din terminal
 ./joc.exe
