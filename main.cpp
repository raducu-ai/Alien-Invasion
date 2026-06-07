#include <iostream>
#include <SDL2/SDL.h>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <fstream>
#include <string>
#include <ctime>

const int LATIME = 800, INALTIME = 600;
const int FPS = 60;
const float PI = 3.14159f;

struct Punct2D { float x, y; Punct2D(float x=0, float y=0) : x(x), y(y) {} };

bool verificaColiziune(float x1, float y1, float latime1, float inaltime1, float x2, float y2, float latime2, float inaltime2) {
    return x1 < x2 + latime2 && x1 + latime1 > x2 && y1 < y2 + inaltime2 && y1 + inaltime1 > y2;
}

template<typename T> T limiteazaValoare(T valoare, T minim, T maxim) {
    return valoare < minim ? minim : (valoare > maxim ? maxim : valoare);
}

SDL_Texture* incarcaTextura(SDL_Renderer* renderer, const std::string& fisier) {
    SDL_Surface* suprafata = SDL_LoadBMP(fisier.c_str());
    if (suprafata != nullptr) {
        SDL_SetColorKey(suprafata, SDL_TRUE, SDL_MapRGB(suprafata->format, 0, 0, 0));
        SDL_Texture* textura = SDL_CreateTextureFromSurface(renderer, suprafata);
        SDL_FreeSurface(suprafata);
        return textura;
    } else {
        std::cout << "[ERROR] Nu am putut incarca imaginea " << fisier << ": " << SDL_GetError() << "\n";
        return nullptr;
    }
}

static const unsigned char font5x5[37][5] = {
    {0x1F,0x11,0x1F,0x11,0x11}, {0x1E,0x11,0x1E,0x11,0x1E}, {0x1F,0x10,0x10,0x10,0x1F}, {0x1E,0x11,0x11,0x11,0x1E},
    {0x1F,0x10,0x1E,0x10,0x1F}, {0x1F,0x10,0x1E,0x10,0x10}, {0x1F,0x10,0x17,0x11,0x1F}, {0x11,0x11,0x1F,0x11,0x11},
    {0x1F,0x04,0x04,0x04,0x1F}, {0x0F,0x02,0x02,0x12,0x0C}, {0x11,0x12,0x1C,0x12,0x11}, {0x10,0x10,0x10,0x10,0x1F},
    {0x11,0x1B,0x15,0x11,0x11}, {0x11,0x19,0x15,0x13,0x11}, {0x0E,0x11,0x11,0x11,0x0E}, {0x1E,0x11,0x1E,0x10,0x10},
    {0x0E,0x11,0x11,0x15,0x0F}, {0x1E,0x11,0x1E,0x12,0x11}, {0x0F,0x10,0x0E,0x01,0x1E}, {0x1F,0x04,0x04,0x04,0x04},
    {0x11,0x11,0x11,0x11,0x0E}, {0x11,0x11,0x11,0x0A,0x04}, {0x11,0x11,0x15,0x1B,0x11}, {0x11,0x0A,0x04,0x0A,0x11},
    {0x11,0x11,0x0E,0x04,0x04}, {0x1F,0x02,0x04,0x08,0x1F}, {0x1F,0x11,0x11,0x11,0x1F}, {0x04,0x0C,0x04,0x04,0x0E},
    {0x1F,0x01,0x1F,0x10,0x1F}, {0x1F,0x01,0x1F,0x01,0x1F}, {0x11,0x11,0x1F,0x01,0x01}, {0x1F,0x10,0x1F,0x01,0x1F},
    {0x1F,0x10,0x1F,0x11,0x1F}, {0x1F,0x01,0x02,0x04,0x04}, {0x1F,0x11,0x1F,0x11,0x1F}, {0x1F,0x11,0x1F,0x01,0x1F},
    {0x00,0x00,0x1B,0x0E,0x04}
};

int indexCaracter(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    return (c == '_') ? 36 : -1;
}

void deseneazaText(SDL_Renderer* renderer, const std::string& text, float x, float y, float scara, Uint8 rosu=255, Uint8 verde=255, Uint8 albastru=255, Uint8 opacitate=255) {
    SDL_SetRenderDrawColor(renderer, rosu, verde, albastru, opacitate);
    float cursor = x;
    for (char c : text) {
        if (c >= 'a' && c <= 'z') c -= 32;
        if (c == ' ') { cursor += 8.0f * scara; continue; }
        if (c == ':') {
            SDL_Rect d1{(int)(cursor + 2*scara), (int)(y + 1*scara), (int)scara, (int)scara};
            SDL_Rect d2{(int)(cursor + 2*scara), (int)(y + 3*scara), (int)scara, (int)scara};
            SDL_RenderFillRect(renderer, &d1); SDL_RenderFillRect(renderer, &d2);
            cursor += 6.0f * scara; continue;
        }
        int idx = indexCaracter(c);
        if (idx >= 0) {
            for (int r = 0; r < 5; r++)
                for (int col = 0; col < 5; col++)
                    if (font5x5[idx][r] & (1 << (4 - col))) {
                        SDL_Rect rect{(int)(cursor + col * scara), (int)(y + r * scara), (int)scara, (int)scara};
                        SDL_RenderFillRect(renderer, &rect);
                    }
        }
        cursor += 8.0f * scara;
    }
}

void deseneazaInima(SDL_Renderer* renderer, float x, float y, float scara) {
    SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);
    SDL_Rect r1{(int)x, (int)y, (int)scara, (int)scara};
    SDL_Rect r2{(int)(x + scara), (int)y, (int)scara, (int)scara};
    SDL_Rect r3{(int)(x + 0.5f * scara), (int)(y + scara), (int)scara, (int)scara};
    SDL_RenderFillRect(renderer, &r1); SDL_RenderFillRect(renderer, &r2); SDL_RenderFillRect(renderer, &r3);
}

struct Particula {
    Punct2D pozitie, viteza; float timpViata, timpViataMaxim; int r, g, b;
    Particula(float x, float y, float vx, float vy, int r, int g, int b, float viata) : pozitie(x,y), viteza(vx,vy), timpViata(viata), timpViataMaxim(viata), r(r), g(g), b(b) {}
    void actualizeaza() { pozitie.x += viteza.x; pozitie.y += viteza.y; viteza.y += 0.08f; timpViata--; }
    void deseneaza(SDL_Renderer* ren) const {
        SDL_SetRenderDrawColor(ren, r, g, b, (int)(255 * timpViata / timpViataMaxim));
        SDL_RenderDrawPoint(ren, (int)pozitie.x, (int)pozitie.y);
    }
};

void creeazaExplozie(std::vector<Particula>& particule, float x, float y, int cantitate) {
    for (int i = 0; i < cantitate; i++) {
        float unghi = (2.0f * PI * i) / cantitate, viteza = 1.5f + (rand() % 40) / 20.0f;
        particule.emplace_back(x, y, cos(unghi)*viteza, sin(unghi)*viteza, 200 + rand()%55, 100 + rand()%100, rand()%50, 20 + rand()%15);
    }
}

struct Jucator {
    Punct2D pozitie, viteza;
    float latime=140, inaltime=140, vitezaMiscare=9; 
    int scut=100;
    SDL_Texture* texturaNava = nullptr;

    Jucator() : pozitie(LATIME/2 - 70, INALTIME - 170), viteza(0,0) {} 

    void incarcaImagine(SDL_Renderer* renderer) {
        texturaNava = incarcaTextura(renderer, "nava.bmp");
    }

    void actualizeaza() {
        pozitie.x = limiteazaValoare(pozitie.x + viteza.x, 10.0f, LATIME - latime - 10.0f);
        pozitie.y = limiteazaValoare(pozitie.y + viteza.y, 80.0f, INALTIME - inaltime - 10.0f);
    }

    void deseneaza(SDL_Renderer* ren, bool invincibil) const {
        if (texturaNava != nullptr) {
            SDL_Rect destinatie = {(int)pozitie.x, (int)pozitie.y, (int)latime, (int)inaltime};
            if (invincibil) SDL_SetTextureColorMod(texturaNava, 255, 100, 100);
            else SDL_SetTextureColorMod(texturaNava, 255, 255, 255);
            SDL_RenderCopy(ren, texturaNava, NULL, &destinatie);
        } else {
            SDL_SetRenderDrawColor(ren, invincibil ? 180 : 0, 255, 180, 255);
            SDL_RenderDrawLine(ren, (int)(pozitie.x + latime/2), (int)pozitie.y, (int)pozitie.x, (int)(pozitie.y + inaltime));
            SDL_RenderDrawLine(ren, (int)pozitie.x, (int)(pozitie.y + inaltime), (int)(pozitie.x + latime), (int)(pozitie.y + inaltime));
            SDL_RenderDrawLine(ren, (int)(pozitie.x + latime), (int)(pozitie.y + inaltime), (int)(pozitie.x + latime/2), (int)pozitie.y);
        }
    }

    void curata() {
        if (texturaNava) SDL_DestroyTexture(texturaNava);
    }
};

struct Proiectil {
    Punct2D pozitie; float latime=24, inaltime=48, vitezaMiscare=10; int timpViata=140, daune;
    Proiectil(float x, float y, int d) : pozitie(x,y), daune(d) {}
    void actualizeaza() { pozitie.y -= vitezaMiscare; timpViata--; }
    void deseneaza(SDL_Renderer* ren, SDL_Texture* texBullet) const {
        if (texBullet != nullptr) {
            SDL_Rect destinatie = {(int)(pozitie.x - latime/2), (int)pozitie.y, (int)latime, (int)inaltime};
            SDL_RenderCopy(ren, texBullet, NULL, &destinatie);
        } else {
            SDL_SetRenderDrawColor(ren, 255, 255, 120, 255);
            SDL_Rect dreptunghi{(int)(pozitie.x - latime/2), (int)pozitie.y, (int)latime, (int)inaltime};
            SDL_RenderFillRect(ren, &dreptunghi);
        }
    }
};

enum TipObiect { PROIECTIL_INAMIC, BANI, IMBUNATATIRE };
struct ObiectCazator {
    Punct2D pozitie, viteza; float dimensiune; TipObiect tip; int valoare;
    ObiectCazator(float x, float y, TipObiect t, int v=0, Punct2D vit=Punct2D(0,0)) : pozitie(x,y), viteza(vit), tip(t), valoare(v) {
        dimensiune = (t == PROIECTIL_INAMIC) ? 24 : ((t == BANI) ? 20 : 24);
        if (viteza.x == 0 && viteza.y == 0) viteza = Punct2D(0, t == PROIECTIL_INAMIC ? 4.0f : 2.0f);
    }
    void actualizeaza() { pozitie.x += viteza.x; pozitie.y += viteza.y; }
    
    void deseneaza(SDL_Renderer* ren, SDL_Texture* texOu, SDL_Texture* texCoin, SDL_Texture* texUpgrade) const {
        SDL_Texture* texCurent = nullptr;
        if (tip == PROIECTIL_INAMIC) texCurent = texOu;
        else if (tip == BANI) texCurent = texCoin;
        else if (tip == IMBUNATATIRE) texCurent = texUpgrade;

        if (texCurent != nullptr) {
            SDL_Rect destinatie = {(int)(pozitie.x - dimensiune/2), (int)(pozitie.y - dimensiune/2), (int)dimensiune, (int)dimensiune};
            SDL_RenderCopy(ren, texCurent, NULL, &destinatie);
        } else {
            if(tip == PROIECTIL_INAMIC) SDL_SetRenderDrawColor(ren, 255, 220, 0, 255);
            else if(tip == BANI) SDL_SetRenderDrawColor(ren, 255, 220, 40, 255);
            else SDL_SetRenderDrawColor(ren, 0, 210, 255, 255);
            SDL_Rect dreptunghi{(int)(pozitie.x - dimensiune/2), (int)(pozitie.y - dimensiune/2), (int)dimensiune, (int)dimensiune};
            SDL_Rect fillRect{(int)(pozitie.x - dimensiune/2), (int)(pozitie.y - dimensiune/2), (int)dimensiune, (int)dimensiune};
            SDL_RenderFillRect(ren, &fillRect);
        }
    }
};

struct Inamic {
    Punct2D pozitie, viteza; float latime, inaltime; int viata, viataMaxima, timpPanaLaTragere=0; bool esteSef;
    Inamic(float x, float y, float vx, int hp, bool boss) : pozitie(x,y), viteza(vx,0), latime(boss?160:50), inaltime(boss?140:50), viata(hp), viataMaxima(hp), esteSef(boss) {}
    void actualizeaza() {
        pozitie.x += viteza.x; pozitie.y += viteza.y;
        if (pozitie.x < 5 || pozitie.x + latime > LATIME - 5 || (esteSef && (pozitie.x < 30 || pozitie.x + latime > LATIME - 30))) viteza.x *= -1;
        timpPanaLaTragere++;
    }
    bool estePregatitSaTraga() const { return timpPanaLaTragere > (esteSef ? 45 : 90) && (rand() % 100 < (esteSef ? 20 : 10)); }
    
    void deseneaza(SDL_Renderer* ren, SDL_Texture* texPui, SDL_Texture* texBoss) const {
        SDL_Texture* texCurent = esteSef ? texBoss : texPui;
        
        if (texCurent != nullptr) {
            SDL_Rect destinatie = {(int)pozitie.x, (int)pozitie.y, (int)latime, (int)inaltime};
            SDL_RenderCopy(ren, texCurent, NULL, &destinatie);
        } else {
            SDL_SetRenderDrawColor(ren, esteSef ? 190 : 225, esteSef ? 60 : 120, esteSef ? 60 : 20, 255);
            SDL_Rect dreptunghi{(int)pozitie.x, (int)pozitie.y, (int)latime, (int)inaltime};
            SDL_RenderFillRect(ren, &dreptunghi);
        }
        
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        SDL_Rect baraViata{(int)(pozitie.x + 5), (int)(pozitie.y - 10), (int)((latime - 10) * viata / viataMaxima), 6};
        SDL_RenderFillRect(ren, &baraViata);
    }
};

enum StareJoc { STARE_MENIU, STARE_JOC, STARE_SCOR_MAXIM, STARE_TRANZITIE_NIVEL };

class Joc {
public:
    SDL_Renderer* renderer;
    SDL_Window* fereastraRef = nullptr;
    StareJoc stare = STARE_MENIU;
    Jucator jucator;
    std::vector<Proiectil> proiectile; std::vector<Inamic> inamici;
    std::vector<ObiectCazator> obiecte; std::vector<Particula> particule;

    SDL_Texture* texturaPui = nullptr;
    SDL_Texture* texturaBoss = nullptr;
    SDL_Texture* texturaOu = nullptr;
    SDL_Texture* texturaInima = nullptr;
    SDL_Texture* texturaCoin = nullptr;
    SDL_Texture* texturaUpgrade = nullptr;
    SDL_Texture* texturaBullet = nullptr;
    SDL_Texture* texturaBackground = nullptr;

    int scor=0, vieti=3, nivel=1, cadre=0, timpAsteptareTragere=0, invincibilitate=0, nivelArma=1, timpTranzitie=0;
    bool esteInDerulare = true, tastaStanga = false, tastaDreapta = false, tastaSus = false, tastaJos = false, tastaSpatiu = false, mouseClick = false, mouseApasat = false;
    bool esteFullscreen = true;
    std::string numeScorMaxim = "NOBODY", numeIntrodus = "";
    int scorMaxim = 0, mouseX = 0, mouseY = 0;
    SDL_Rect butonStart{LATIME/2-180, INALTIME/2+10, 360, 64};
    SDL_Rect butonScoruri{LATIME/2-180, INALTIME/2+90, 360, 64};
    SDL_Rect butonIesire{LATIME/2-180, INALTIME/2+170, 360, 64};
    SDL_Rect butonInapoi{LATIME/2-110, INALTIME-140, 220, 56};

    Joc(SDL_Renderer* r, SDL_Window* w) : renderer(r), fereastraRef(w) {
        incarcaScorMaxim();
        jucator.incarcaImagine(renderer);
        
        texturaPui = incarcaTextura(renderer, "chicken.bmp");
        texturaBoss = incarcaTextura(renderer, "boss.bmp");
        texturaOu = incarcaTextura(renderer, "egg.bmp");
        texturaInima = incarcaTextura(renderer, "heart.bmp");
        texturaCoin = incarcaTextura(renderer, "coin.bmp");
        texturaUpgrade = incarcaTextura(renderer, "upgrade.bmp");
        texturaBullet = incarcaTextura(renderer, "bullet.bmp");
        texturaBackground = incarcaTextura(renderer, "background.bmp");

        reseteazaNivel(true);
    }

    ~Joc() { 
        jucator.curata(); 
        if (texturaPui) SDL_DestroyTexture(texturaPui);
        if (texturaBoss) SDL_DestroyTexture(texturaBoss);
        if (texturaOu) SDL_DestroyTexture(texturaOu);
        if (texturaInima) SDL_DestroyTexture(texturaInima);
        if (texturaCoin) SDL_DestroyTexture(texturaCoin);
        if (texturaUpgrade) SDL_DestroyTexture(texturaUpgrade);
        if (texturaBullet) SDL_DestroyTexture(texturaBullet);
        if (texturaBackground) SDL_DestroyTexture(texturaBackground);
    }

    void incarcaScorMaxim() { std::ifstream f("highscore.txt"); if (f.is_open()) { std::getline(f, numeScorMaxim); f >> scorMaxim; } }
    void salveazaScorMaxim() { std::ofstream f("highscore.txt"); if (f.is_open()) f << numeScorMaxim << "\n" << scorMaxim << "\n"; }

    void reseteazaNivel(bool complet = false) {
        if (complet) {
            scor=0; vieti=3; nivel=1; nivelArma=1;
            jucator.pozitie = Punct2D(LATIME/2 - jucator.latime/2, INALTIME - 140);
            jucator.vitezaMiscare = 10; jucator.scut = 120;
        }
        proiectile.clear(); inamici.clear(); obiecte.clear(); particule.clear();
        int nrInamici = (nivel <= 3) ? (3 + nivel) : (nivel % 5 == 0 ? 1 : std::min(18, 4 + nivel * 2));
        for (int i = 0; i < nrInamici; i++) {
            bool esteSef = (nivel % 5 == 0);
            float viteza = esteSef ? (3.2f + (nivel/5)*0.15f) : (i%2 ? 1.8f + nivel*0.06f : -1.8f - nivel*0.06f);
            int viata = esteSef ? (150 + (nivel/5) * (nivel/5) * 120) : (nivel <= 3 ? 3 + nivel : 4 + nivel*2);
            inamici.emplace_back(30 + (i * 60) % (LATIME - 120), 40, viteza, viata, esteSef);
        }
    }

    bool inButon(const SDL_Rect& r) {
        return mouseX >= r.x && mouseX <= r.x+r.w && mouseY >= r.y && mouseY <= r.y+r.h;
    }

    void proceseazaEvenimente() {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) esteInDerulare = false;
            if (e.type == SDL_MOUSEMOTION) { mouseX = e.motion.x; mouseY = e.motion.y; }
            if (e.type == SDL_MOUSEBUTTONDOWN) { mouseClick = true; mouseApasat = true; mouseX = e.button.x; mouseY = e.button.y; }
            if (e.type == SDL_MOUSEBUTTONUP) { mouseClick = false; mouseApasat = false; }

            if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
                bool apasat = (e.type == SDL_KEYDOWN);
                SDL_Keycode tasta = e.key.keysym.sym;

                if (tasta == SDLK_a || tasta == SDLK_LEFT) tastaStanga = apasat;
                if (tasta == SDLK_d || tasta == SDLK_RIGHT) tastaDreapta = apasat;
                if (tasta == SDLK_w || tasta == SDLK_UP) tastaSus = apasat;
                if (tasta == SDLK_s || tasta == SDLK_DOWN) tastaJos = apasat;
                if (tasta == SDLK_SPACE || tasta == SDLK_z) tastaSpatiu = apasat;

                if (apasat) {
                    if (tasta == SDLK_ESCAPE) {
                        if (esteFullscreen) {
                            SDL_SetWindowFullscreen(fereastraRef, 0); 
                            SDL_SetWindowPosition(fereastraRef, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
                            esteFullscreen = false;
                        } else {
                            SDL_SetWindowFullscreen(fereastraRef, SDL_WINDOW_FULLSCREEN_DESKTOP); 
                            esteFullscreen = true;
                        }
                    }
                    if (stare == STARE_MENIU) {
                        if (tasta == SDLK_BACKSPACE && !numeIntrodus.empty()) numeIntrodus.pop_back();
                        else if (tasta == SDLK_SPACE && numeIntrodus.size() < 15) numeIntrodus.push_back(' ');
                        else if (((tasta >= 'a' && tasta <= 'z') || (tasta >= '0' && tasta <= '9') || tasta == '_') && numeIntrodus.size() < 15) numeIntrodus.push_back((char)tasta);
                        else if (tasta == SDLK_RETURN) { stare = STARE_JOC; reseteazaNivel(true); }
                    } else if (stare == STARE_SCOR_MAXIM && tasta == SDLK_RETURN) stare = STARE_MENIU;
                }
            }

            if (mouseApasat) {
                if (stare == STARE_MENIU && inButon(butonStart)) { stare = STARE_JOC; reseteazaNivel(true); mouseApasat = false; }
                else if (stare == STARE_MENIU && inButon(butonScoruri)) { stare = STARE_SCOR_MAXIM; mouseApasat = false; }
                else if (stare == STARE_MENIU && inButon(butonIesire)) esteInDerulare = false;
                else if (stare == STARE_SCOR_MAXIM && inButon(butonInapoi)) { stare = STARE_MENIU; mouseApasat = false; }
            }
        }
    }

    void actualizeaza() {
        cadre++;
        if (stare == STARE_TRANZITIE_NIVEL && --timpTranzitie <= 0) { stare = STARE_JOC; reseteazaNivel(); }
        if (stare != STARE_JOC) return;

        miscaJucatorulSiTrage();
        curataEntitatiInactive();
        gestioneazaInamici();
        verificaColiziuni();

        if (vieti <= 0) {
            if (scor > scorMaxim) { scorMaxim = scor; numeScorMaxim = numeIntrodus.empty() ? "PLAYER" : numeIntrodus; salveazaScorMaxim(); }
            stare = STARE_MENIU;
        }
    }

    void miscaJucatorulSiTrage() {
        jucator.viteza.x = (tastaDreapta - tastaStanga) * jucator.vitezaMiscare;
        jucator.viteza.y = (tastaJos - tastaSus) * jucator.vitezaMiscare;
        jucator.actualizeaza();

        if ((tastaSpatiu || mouseClick) && timpAsteptareTragere <= 0) {
            int d = 2 + nivelArma / 2;
            
            int numarGloante = 1;
            if (nivelArma >= 9) numarGloante = 5;
            else if (nivelArma >= 7) numarGloante = 4;
            else if (nivelArma >= 5) numarGloante = 3;
            else if (nivelArma >= 3) numarGloante = 2;
            
            float spacing = 15.0f;
            
            float latimeGrupGloante = (numarGloante - 1) * spacing;
            float startX = (jucator.pozitie.x + jucator.latime / 2.0f) - (latimeGrupGloante / 2.0f) - 5.0f;

            for(int i = 0; i < numarGloante; ++i) {
                proiectile.emplace_back(startX + i * spacing, jucator.pozitie.y + 10.0f, d);
            }
            
            timpAsteptareTragere = std::max(6, 14 - nivelArma);
        }
        if (timpAsteptareTragere > 0) timpAsteptareTragere--;
        if (invincibilitate > 0) invincibilitate--;
    }

    void curataEntitatiInactive() {
        for (auto& p : proiectile) p.actualizeaza();
        for (auto& p : particule) p.actualizeaza();
        for (auto& o : obiecte) o.actualizeaza();

        proiectile.erase(std::remove_if(proiectile.begin(), proiectile.end(), [](const Proiectil& p){ return p.timpViata <= 0 || p.pozitie.y < -20; }), proiectile.end());
        particule.erase(std::remove_if(particule.begin(), particule.end(), [](const Particula& p){ return p.timpViata <= 0; }), particule.end());
        obiecte.erase(std::remove_if(obiecte.begin(), obiecte.end(), [](const ObiectCazator& o){ return o.pozitie.y > INALTIME + 20 || o.pozitie.x < -40 || o.pozitie.x > LATIME + 40; }), obiecte.end());
    }

    void gestioneazaInamici() {
        if (inamici.empty()) { nivel++; stare = STARE_TRANZITIE_NIVEL; timpTranzitie = 180; }
        for (auto& inamic : inamici) {
            inamic.actualizeaza();
            if (inamic.estePregatitSaTraga()) {
                if (inamic.esteSef) {
                    float offsetStart = -20.0f * ((3 + nivel/5) - 1) / 2.0f;
                    float spawnY = inamic.pozitie.y + inamic.inaltime - 10.0f; 
                    
                    for (int i = 0; i < 3 + nivel/5; i++)
                        obiecte.emplace_back(inamic.pozitie.x + inamic.latime/2 + offsetStart + i*20.0f, spawnY, PROIECTIL_INAMIC, 0, Punct2D(0, 4.0f));
                } else obiecte.emplace_back(inamic.pozitie.x + inamic.latime/2, inamic.pozitie.y + inamic.inaltime, PROIECTIL_INAMIC);
                inamic.timpPanaLaTragere = 0;
            }
        }
    }

    void verificaColiziuni() {
        for (auto itP = proiectile.begin(); itP != proiectile.end();) {
            bool lovit = false;
            for (auto itI = inamici.begin(); itI != inamici.end(); ++itI) {
                if (verificaColiziune(itP->pozitie.x, itP->pozitie.y, itP->latime, itP->inaltime, itI->pozitie.x, itI->pozitie.y, itI->latime, itI->inaltime)) {
                    itI->viata -= itP->daune;
                    creeazaExplozie(particule, itP->pozitie.x, itP->pozitie.y, 8);
                    if (itI->viata <= 0) {
                        int rec = itI->esteSef ? 200 + nivel*5 : 10 + nivel*2; scor += rec;
                        obiecte.emplace_back(itI->pozitie.x + itI->latime/2, itI->pozitie.y + itI->inaltime/2, BANI, rec);
                        if (rand() % 10 == 0) obiecte.emplace_back(itI->pozitie.x + itI->latime/2, itI->pozitie.y + itI->inaltime/2, IMBUNATATIRE);
                        creeazaExplozie(particule, itI->pozitie.x + itI->latime/2, itI->pozitie.y + itI->inaltime/2, 18);
                        inamici.erase(itI);
                    }
                    lovit = true; break;
                }
            }
            if(lovit) itP = proiectile.erase(itP); else ++itP;
        }

        for (auto itO = obiecte.begin(); itO != obiecte.end();) {
            float hitboxW = 30.0f; 
            float hitboxH = 40.0f; 
            float hitboxX = jucator.pozitie.x + (jucator.latime - hitboxW) / 2.0f; 
            float hitboxY = jucator.pozitie.y + (jucator.inaltime - hitboxH) / 2.0f + 15.0f; 

            float ouHitboxW = 10.0f;
            float ouHitboxH = 10.0f;
            float ouHitboxX = itO->pozitie.x - ouHitboxW / 2.0f;
            float ouHitboxY = itO->pozitie.y - ouHitboxH / 2.0f;

            if (verificaColiziune(hitboxX, hitboxY, hitboxW, hitboxH, ouHitboxX, ouHitboxY, ouHitboxW, ouHitboxH)) {
                if (itO->tip == PROIECTIL_INAMIC && invincibilitate == 0) { 
                    vieti--; 
                    invincibilitate = FPS * 3; 
                    creeazaExplozie(particule, jucator.pozitie.x+jucator.latime/2, jucator.pozitie.y+jucator.inaltime/2, 24); 
                }
                else if (itO->tip == BANI) { 
                    scor += itO->valoare; 
                    creeazaExplozie(particule, itO->pozitie.x, itO->pozitie.y, 10); 
                }
                else if (itO->tip == IMBUNATATIRE) { 
                    nivelArma = std::min(9, nivelArma + 1); 
                    creeazaExplozie(particule, itO->pozitie.x, itO->pozitie.y, 12); 
                }
                itO = obiecte.erase(itO);
            } else ++itO;
        }
    }

    void deseneaza() {
        SDL_SetRenderDrawColor(renderer, 8, 12, 35, 255);
        SDL_RenderClear(renderer);

        if (texturaBackground != nullptr) {
            SDL_RenderCopy(renderer, texturaBackground, NULL, NULL);
        }

        if (stare == STARE_MENIU) deseneazaMeniu();
        else if (stare == STARE_SCOR_MAXIM) deseneazaEcranScor();
        else if (stare == STARE_TRANZITIE_NIVEL) deseneazaText(renderer, "LEVEL " + std::to_string(nivel), 280, 250, 5);
        else if (stare == STARE_JOC) deseneazaEcranJoc();

        SDL_RenderPresent(renderer);
    }

    void deseneazaMeniu() {
        deseneazaText(renderer, "ALIEN INVASION", LATIME/2 - 280, INALTIME/2 - 140, 5, 255, 255, 255);
        deseneazaText(renderer, "NAME: " + numeIntrodus + ((cadre/30)%2==0 ? "_" : ""), LATIME/2 - 100, INALTIME/2 - 20, 3, 200, 200, 255);

        auto deseneazaBtn = [&](const SDL_Rect& r, const std::string& txt) {
            bool hover = inButon(r);
            SDL_SetRenderDrawColor(renderer, hover?60:30, hover?140:80, hover?200:120, 200);
            SDL_RenderFillRect(renderer, &r);
            deseneazaText(renderer, txt, r.x + r.w/2 - (txt.size()*20)/2, r.y + r.h/2 - 12, 2.5f);
        };
        deseneazaBtn(butonStart, "START");
        deseneazaBtn(butonScoruri, "HIGH SCORE");
        deseneazaBtn(butonIesire, "EXIT");
    }

    void deseneazaEcranScor() {
        deseneazaText(renderer, "HIGH SCORE", LATIME/2 - 160, 80, 4, 255, 255, 255);
        std::string txt = "BEST: " + numeScorMaxim + " - " + std::to_string(scorMaxim);
        deseneazaText(renderer, txt, LATIME/2 - (txt.size()*24)/2, 220, 3, 200, 200, 255);
        bool hover = inButon(butonInapoi);
        SDL_SetRenderDrawColor(renderer, hover?60:30, hover?140:80, hover?200:120, 200);
        SDL_RenderFillRect(renderer, &butonInapoi);
        deseneazaText(renderer, "BACK", butonInapoi.x + 55, butonInapoi.y + 15, 2.2f);
    }

    void deseneazaEcranJoc() {
        if (invincibilitate > 0) {
            SDL_SetRenderDrawColor(renderer, 255, 120, 120, 80);
            SDL_Rect f{0, 0, LATIME, INALTIME};
            SDL_RenderFillRect(renderer, &f);
        }
        
        jucator.deseneaza(renderer, invincibilitate > 0);
        for (auto& p : proiectile) p.deseneaza(renderer, texturaBullet); 
        for (auto& i : inamici) i.deseneaza(renderer, texturaPui, texturaBoss);
        for (auto& o : obiecte) o.deseneaza(renderer, texturaOu, texturaCoin, texturaUpgrade); 
        for (auto& p : particule) p.deseneaza(renderer);

        std::string tScor = "SCORE: " + std::to_string(scor);
        deseneazaText(renderer, tScor, LATIME - 20 - tScor.size()*24, 20, 3);
        
        for (int i = 0; i < vieti; i++) {
            if (texturaInima != nullptr) {
                SDL_Rect dest = {(int)(20.0f + i * 36.0f), 20, 30, 30}; 
                SDL_RenderCopy(renderer, texturaInima, NULL, &dest);
            } else {
                deseneazaInima(renderer, 20.0f + i * 33.6f, 20.0f, 12.0f);
            }
        }
        deseneazaText(renderer, "WEAPON: " + std::to_string(nivelArma), 20, 560, 2.5f);
    }
};

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    
    SDL_Window* fereastra = SDL_CreateWindow("Alien Invasion", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, LATIME, INALTIME, SDL_WINDOW_FULLSCREEN_DESKTOP);
    SDL_Renderer* sistemDesenare = SDL_CreateRenderer(fereastra, -1, SDL_RENDERER_ACCELERATED);
    
    SDL_RenderSetLogicalSize(sistemDesenare, LATIME, INALTIME);
    SDL_SetRenderDrawBlendMode(sistemDesenare, SDL_BLENDMODE_BLEND);
    srand((unsigned)time(NULL));

    Joc joc(sistemDesenare, fereastra);
    while (joc.esteInDerulare) {
        joc.proceseazaEvenimente();
        joc.actualizeaza();
        joc.deseneaza();
        SDL_Delay(1000 / FPS);
    }

    SDL_DestroyRenderer(sistemDesenare);
    SDL_DestroyWindow(fereastra);
    SDL_Quit();
    return 0;
}