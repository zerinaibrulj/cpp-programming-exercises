#include <iostream>
using namespace std;

//Z0.1
char* alocirajTekst(const char* tekst) {
    if (tekst == nullptr)
        return nullptr;
    int vel = strlen(tekst) + 1;
    char* novi = new char[vel];
    strcpy_s(novi, vel, tekst);
    return novi;
}

struct Datum
{
    int* _dan{ nullptr };
    int* _mjesec{ nullptr };
    int* _godina{ nullptr };

    //Z1.1
    void unos(int d, int m, int g) {
        setDan(d);
        setMjesec(m);
        setGodina(g);
    }
    //Z1.2
    void unos(Datum& datum) {
        setDan(datum.getDan());
        setMjesec(datum.getMjesec());
        setGodina(datum.getGodina());
    }
    //Z1.3
    void unos(Datum* datum) {
        setDan(datum->getDan());
        setMjesec(datum->getMjesec());
        setGodina(datum->getGodina());
    }
    //Z1.4
    int getDan() { return (_dan == nullptr) ? 1 : *_dan; }
    int getMjesec() { return (_mjesec == nullptr) ? 1 : *_mjesec; }
    int getGodina() { return (_godina == nullptr) ? 2023 : *_godina; }
    //Z1.5
    void setDan(int dan) {
        if (_dan == nullptr)
            _dan = new int;
        *_dan = dan;
    }
    //Z1.6
    void setMjesec(int mjesec) {
        if (_mjesec == nullptr)
            _mjesec = new int;
        *_mjesec = mjesec;
    }
    //Z1.7
    void setGodina(int godina) {
        if (_godina == nullptr)
            _godina = new int;
        *_godina = godina;
    }
    //Z1.8
    void ispis() {
        cout << getDan() << "." << getMjesec() << "." << getGodina();
    }
    //Z1.9
    void dealokacija() {
        delete _dan, delete _mjesec, delete _godina;
        _dan = _mjesec = _godina = nullptr;
    }
};
//Z1.10
bool areEqual(Datum& d1, Datum& d2) {
    return d1.getDan() == d2.getDan()
        && d1.getMjesec() == d2.getMjesec()
        && d1.getGodina() == d2.getGodina();
}
//Z1.11
Datum& getStarijiDatum(Datum& d1, Datum& d2) {
    if (d1.getGodina() < d2.getGodina())
        return d1;
    else if (d1.getGodina() == d2.getGodina())
    {
        if (d1.getMjesec() < d2.getMjesec())
            return d1;
        else if (d1.getMjesec() == d2.getMjesec()) {
            if (d1.getDan() <= d2.getDan())
                return d1;
            return d2;
        }
        return d2;
    }
    return d2;
}
//Z1.12
Datum& getNovijiDatum(Datum& d1, Datum& d2) {
    if (areEqual(getStarijiDatum(d1, d2), d1))
        return d2;
    return d1;
}
//Z1.13
Datum* getNajstarijiDatum(Datum datumi[], int size) {
    Datum* temp = &datumi[0];
    for (int i = 0; i < size; i++)
        temp = &getStarijiDatum(*temp, datumi[i]);
    return temp;
}
//Z1.14
Datum* getNajnovijiDatum(Datum datumi[], int size) {
    Datum* temp = &datumi[0];
    for (int i = 0; i < size; i++)
        temp = &getNovijiDatum(*temp, datumi[i]);
    return temp;
}

struct Glumac {
    char _jmbg[14] = "";
    char* _ime = nullptr;
    char* _prezime = nullptr;
    Datum* _datumRodjenja = nullptr;
    char* _mjestoRodjenja = nullptr;
    char _drzava[100] = "";
    bool _spol; //1:Muski, 0:Zenski
    //Z2.1
    void unos(const char* jmbg, const char* ime, const char* prezime, Datum& datumRodjenja, const char* mjestoRodjenja, const char* drzava, bool spol) {
        setJmbg(jmbg);
        setIme(ime);
        setPrezime(prezime);
        setDatumRodjenja(datumRodjenja);
        setMjestoRodjenja(mjestoRodjenja);
        setDrzava(drzava);
        setSpol(spol);
    }
    //Z2.2
    void unos(Glumac& glumac) {
        setJmbg(glumac.getJmbg());
        setIme(glumac.getIme());
        setPrezime(glumac.getPrezime());
        setDatumRodjenja(glumac.getDatumRodjenja());
        setMjestoRodjenja(glumac.getMjestoRodjenja());
        setDrzava(glumac.getDrzava());
        setSpol(glumac.getSpol());
    }
    //Z2.3
    void setJmbg(const char* jmbg) {
        strcpy_s(_jmbg, 14, jmbg);
    }
    //Z2.4
    void setIme(const char* ime) {
        delete[] _ime;
        _ime = alocirajTekst(ime);
    }
    //Z2.5
    void setPrezime(const char* prezime) {
        delete[] _prezime;
        _prezime = alocirajTekst(prezime);
    }
    //Z2.6
    void setDatumRodjenja(Datum& datumRodjenja) {
        if (_datumRodjenja == nullptr)
            _datumRodjenja = new Datum;
        _datumRodjenja->unos(datumRodjenja);
    }
    //Z2.7
    void setMjestoRodjenja(const char* mjestoRodjenja) {
        delete[] _mjestoRodjenja;
        _mjestoRodjenja = alocirajTekst(mjestoRodjenja);
    }
    //Z2.8
    void setDrzava(const char* drzava) {
        strcpy_s(_drzava, 100, drzava);
    }
    //Z2.9
    void setSpol(bool spol) {
        _spol = spol;
    }
    //Z2.10
    const char* getJmbg() { return _jmbg; }
    const char* getIme() { return (_ime == nullptr) ? "" : _ime; }
    const char* getPrezime() { return (_prezime == nullptr) ? "" : _prezime; }
    Datum& getDatumRodjenja() { return *_datumRodjenja; }
    const char* getMjestoRodjenja() { return (_mjestoRodjenja == nullptr) ? "" : _mjestoRodjenja; }
    const char* getDrzava() { return _drzava; }
    bool getSpol() { return _spol; }

    //Z2.11
    void ispis() {
        cout << "Ime i prezime: " << getIme() << " " << getPrezime() << endl;
        cout << "Datum rodjenja: ";
        getDatumRodjenja().ispis();
        cout << endl << "Mjesto i drzava rodjenja: " << getMjestoRodjenja() << ", " << getDrzava() << endl;
        cout << "Spol: " << ((getSpol() == true) ? "Muski" : "Zenski") << endl;
    }
    //Z2.12
    void dealokacija() {
        getDatumRodjenja().dealokacija();
        delete _datumRodjenja;
        delete[] _ime, delete[] _prezime, delete[] _mjestoRodjenja;
        _datumRodjenja = nullptr;
        _ime = _prezime = _mjestoRodjenja = nullptr;
    }
};

struct Film {
    char _filmID[50] = ""; //prema ISAN standardu
    char* _naziv = nullptr;
    char _zanr[40] = "";
    int _godinaIzlaska;
    int _trenutnoGlumaca = 0;
    Glumac _glumackaPostava[20];
    int _trenutnoOcjena = 0;
    int* _ocjene = nullptr; //Dinamicki prosirivati ovaj niz svakim novim dodavanjem
    //Z3.1
    void unos(const char* filmID, const char* naziv, const char* zanr, int godinaIzlaska) {
        setFilmID(filmID);
        setNaziv(naziv);
        setZanr(zanr);
        setGodinaIzlaska(godinaIzlaska);
    }
    //Z3.2
    void unos(Film& film) {
        setFilmID(film.getFilmID());
        setNaziv(film.getNaziv());
        setZanr(film.getZanr());
        setGodinaIzlaska(film.getGodinaIzlaska());
        setGlumackaPostava(film.getGlumackaPostava(), film.getTrenutnoGlumaca());
        setOcjene(film.getOcjene(), film.getTrenutnoOcjena());
    }

    //Z3.3
    void setFilmID(const char* filmID) {
        strcpy_s(_filmID, 30, filmID);
    }
    //Z3.4
    void setNaziv(const char* naziv) {
        delete[] _naziv;
        _naziv = alocirajTekst(naziv);
    }
    //Z3.5
    void setZanr(const char* zanr) {
        strcpy_s(_zanr, 40, zanr);
    }
    //Z3.6
    void setGodinaIzlaska(int godinaIzlaska) {
        _godinaIzlaska = godinaIzlaska;
    }

    //Z3.7
    void setGlumackaPostava(Glumac* _glumci, int velicina) {
        _trenutnoGlumaca = velicina;
        for (int i = 0; i < _trenutnoGlumaca; i++) {
            _glumackaPostava[i].unos(_glumci[i]);
        }
    }
    //Z3.8
    void setOcjene(int* ocjene, int velicina) {
        _trenutnoOcjena = velicina;
        delete[] _ocjene;
        _ocjene = new int[_trenutnoOcjena];
        for (int i = 0; i < _trenutnoOcjena; i++) {
            _ocjene[i] = ocjene[i];
        }
    }
    //Z3.9
    const char* getFilmID() { return _filmID; }
    const char* getNaziv() { return (_naziv == nullptr) ? "" : _naziv; }
    const char* getZanr() { return _zanr; }
    int getGodinaIzlaska() { return _godinaIzlaska; }
    int getTrenutnoGlumaca() { return _trenutnoGlumaca; }
    Glumac* getGlumackaPostava() { return _glumackaPostava; }
    int getTrenutnoOcjena() { return _trenutnoOcjena; }
    int* getOcjene() { return _ocjene; }

    //Z3.10
    bool DodajGlumca(Glumac& g) {
        if (_trenutnoGlumaca == 20)
            return false;
        _glumackaPostava[_trenutnoGlumaca].unos(g);
        _trenutnoGlumaca++;
        return true;
    }

    //Z3.11
    bool DodajOcjenu(int ocjena) {
        int* temp = _ocjene; //privremeno cuvanje adrese starog niza
        _ocjene = new int[_trenutnoOcjena + 1]; // alokacija novog niza (veca za 1)
        for (int i = 0; i < _trenutnoOcjena; i++)
            _ocjene[i] = temp[i]; // kopiranje vrijednosti iz starog niza u novi niz
        delete[]temp; //brisanje starog niza
        temp = nullptr;
        _ocjene[_trenutnoOcjena] = ocjena; //kopiranje vrijednosti 'ocjena' na prvo slobodno mjesto u novom nizu
        _trenutnoOcjena++; //uvecavanje brojaca
        return true;
    }

    //Z3.12
    void ispis() {
        cout << "Naziv filma: " << getNaziv() << endl;
        cout << "Zanr: " << getZanr() << endl;
        cout << "Godina izlaska: " << getGodinaIzlaska() << endl;
        cout << "Trenutno glumaca: " << getTrenutnoGlumaca() << endl;
        cout << "====================================================" << endl;
        for (int i = 0; i < getTrenutnoGlumaca(); i++) {
            _glumackaPostava[i].ispis();
        }
        cout << "====================================================" << endl;
        cout << "Prosjecna ocjena: " << getProsjecnaOcjena() << endl;
        cout << "Ukupno ocjena: " << getTrenutnoOcjena() << endl;
    }

    //Z3.13
    float getProsjecnaOcjena() {
        float suma = 0.0;
        for (int i = 0; i < _trenutnoOcjena; i++)
            suma += _ocjene[i];
        return suma / _trenutnoOcjena;
    }

    //Z3.14
    void dealokacija() {
        delete[] _naziv, delete[] _ocjene;
        _naziv = nullptr, _ocjene = nullptr;
        for (int i = 0; i < _trenutnoGlumaca; i++)
            _glumackaPostava[i].dealokacija();
    }
};

void zadatak1() {
    cout << ":Zadatak 1:" << endl;
    Datum prviMart, danNezavisnosti, danDrzavnosti;
    prviMart.unos(1, 3, 2021);
    danNezavisnosti.unos(prviMart);
    danDrzavnosti.unos(&prviMart);
    danDrzavnosti.setDan(25);
    danDrzavnosti.setMjesec(11);
    danDrzavnosti.setGodina(2021);

    cout << "Dan nezavisnosti: " << endl;
    danNezavisnosti.ispis();
    cout << endl << "Dan drzavnosti: " << endl;
    danDrzavnosti.ispis();
    prviMart.dealokacija();
    danNezavisnosti.dealokacija();
    danDrzavnosti.dealokacija();

    Datum danD, operacijaBarbarossa, sarajevskiAtentat, apolloSlijetanje, blackThursday;
    danD.unos(6, 6, 1944);
    operacijaBarbarossa.unos(22, 6, 1941);
    sarajevskiAtentat.unos(28, 6, 1914);
    apolloSlijetanje.unos(24, 7, 1969);
    blackThursday.unos(24, 10, 1929);

    Datum historijskiDogadjaji[5];
    historijskiDogadjaji[0].unos(danD);
    historijskiDogadjaji[1].unos(operacijaBarbarossa);
    historijskiDogadjaji[2].unos(sarajevskiAtentat);
    historijskiDogadjaji[3].unos(apolloSlijetanje);
    historijskiDogadjaji[4].unos(blackThursday);

    cout << endl << "Najstariji datum: " << endl;
    getNajstarijiDatum(historijskiDogadjaji, 5)->ispis();
    cout << endl << "Najnoviji datum: " << endl;
    getNajnovijiDatum(historijskiDogadjaji, 5)->ispis();

    //DEALOKACIJE
    danD.dealokacija();
    operacijaBarbarossa.dealokacija();
    sarajevskiAtentat.dealokacija();
    apolloSlijetanje.dealokacija();
    blackThursday.dealokacija();
    for (int i = 0; i < 5; i++)
        historijskiDogadjaji[i].dealokacija();
    cout << endl << "dealokacija uspjesna!" << endl;
}
void zadatak2() {
    cout << ":Zadatak 2:" << endl;

    Glumac alPacino, deNiro;
    Datum temp1, temp2;
    temp1.unos(25, 4, 1940);
    temp2.unos(17, 8, 1943);
    alPacino.unos("1304996055555", "Alfredo", "Pacino", temp1, "Manhattan, NYC", "SAD", 1);
    deNiro.unos(alPacino);
    deNiro.setIme("Robert");
    deNiro.setPrezime("De Niro");
    deNiro.setDatumRodjenja(temp2);
    deNiro.setMjestoRodjenja("Greenwich Village");
    deNiro.setDrzava("SAD");
    deNiro.setSpol(1);

    Datum datumi[5];
    datumi[0].unos(7, 6, 1995);
    datumi[1].unos(7, 11, 1991);
    datumi[2].unos(3, 6, 1995);
    datumi[3].unos(5, 6, 1992);
    datumi[4].unos(1, 6, 1993);
    Glumac glumciNarodnogPozorista[5];
    glumciNarodnogPozorista[0].unos("0706995088888", "Barb", "Dwyer", datumi[0], "Mostar", "BiH", 1);
    glumciNarodnogPozorista[1].unos("0711991144488", "Anna", "Graham", datumi[1], "Ostrozac", "BiH", 0);
    glumciNarodnogPozorista[2].unos("0306995099999", "Benjamin", "Button", datumi[2], "Sarajevo", "BiH", 1);
    glumciNarodnogPozorista[3].unos("0506992011993", "Jack", "Pott", datumi[3], "Vogosca", "BiH", 1);
    glumciNarodnogPozorista[4].unos("0106993094444", "Justin", "Case", datumi[4], "Kotor-Varos", "BiH", 1);

    cout << "ispis svih glumaca:: " << endl;
    for (int i = 0; i < 5; i++) {
        cout << "-----------------------------------------------" << endl;
        glumciNarodnogPozorista[i].ispis();
    }
    cout << "-----------------------------------------------" << endl;
    cout << endl;

    //DEALOKACIJE
    temp1.dealokacija();
    temp2.dealokacija();
    alPacino.dealokacija();
    deNiro.dealokacija();
    for (int i = 0; i < 5; i++) {
        datumi[i].dealokacija();
        glumciNarodnogPozorista[i].dealokacija();
    }
    cout << "dealokacija uspjesna!" << endl;
}

void zadatak3() {
    Datum temp1, temp2;
    temp1.unos(25, 4, 1940);
    temp2.unos(17, 8, 1943);
    Glumac alPacino, deNiro;
    alPacino.unos("2504940555551", "Alfredo", "Pacino", temp1, "Manhattan, NYC", "SAD", 1);
    deNiro.unos("1708943055555", "Robert", "De Niro", temp2, "NYC", "SAD", 1);

    Film irishman;
    irishman.unos("XXXX-AAAA-BBBB-CCCC", "The Irishman", "Biografija, krimi, drama", 2019);
    irishman.DodajGlumca(alPacino);
    irishman.DodajGlumca(deNiro);
    irishman.DodajOcjenu(10);
    irishman.DodajOcjenu(8);
    irishman.DodajOcjenu(9);
    irishman.DodajOcjenu(8);
    irishman.DodajOcjenu(8);
    irishman.DodajOcjenu(7);
    irishman.DodajOcjenu(10);

    Film kopija;
    kopija.unos(irishman);
    kopija.ispis();
    //DEALOKACIJE
    irishman.dealokacija();
    kopija.dealokacija();
    alPacino.dealokacija();
    deNiro.dealokacija();
    temp1.dealokacija();
    temp2.dealokacija();
    cout << endl << "dealokacija uspjesna!" << endl;
}

void menu() {
    int nastaviDalje = 1;
    while (nastaviDalje == 1) {
        int izbor = 0;
        do {
            system("cls");
            cout << "::Zadaci::" << endl;
            cout << "(1) Zadatak 1" << endl;
            cout << "(2) Zadatak 2" << endl;
            cout << "(3) Zadatak 3" << endl;
            cout << "Unesite odgovarajuci broj zadatka za testiranje: -->: ";
            cin >> izbor;
            cout << endl;
        } while (izbor < 1 || izbor > 3);
        switch (izbor) {
        case 1: zadatak1(); cout << "Done." << endl; break;
        case 2: zadatak2(); cout << "Done." << endl; break;
        case 3: zadatak3(); cout << "Done." << endl; break;
        default:break;
        }
        do {
            cout << "DA LI ZELITE NASTAVITI DALJE? (1/0): ";
            cin >> nastaviDalje;
        } while (nastaviDalje != 0 && nastaviDalje != 1);
    }
}

int main() {
    menu();
    return 0;
}