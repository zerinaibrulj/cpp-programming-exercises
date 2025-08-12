#include <iostream>
#include <functional>
using namespace std;

enum Mjesec { Januar = 1, Februar, Mart, April, Maj, Juni, Juli, August, Septembar, Oktobar, Novembar, Decembar };
enum class Spol { Muski = 1, Zenski = 0 };

// Z0.1 
char* alociraj(const char* tekst) {
    if (tekst == nullptr)
        return nullptr;
    char* novi = new char[strlen(tekst) + 1];
    strcpy_s(novi, strlen(tekst) + 1, tekst);
    return novi;
}

class Vrijeme {
    int* _sati = nullptr;
    int* _minute = nullptr;
    int* _sekunde = nullptr;
public:
    // Z1.1 :: getteri
    int getSati() const { return (_sati == nullptr) ? 0 : *_sati; }
    int getMinute() const { return (_minute == nullptr) ? 0 : *_minute; }
    int getSekunde() const { return (_sekunde == nullptr) ? 0 : *_sekunde; }

    // Z1.2 :: setteri
    void setSati(int sati) {
        if (_sati == nullptr)
            _sati = new int;
        *_sati = sati;
    }
    void setMinute(int minute) {
        if (_minute == nullptr)
            _minute = new int;
        *_minute = minute;
    }
    void setSekunde(int sekunde) {
        if (_sekunde == nullptr)
            _sekunde = new int;
        *_sekunde = sekunde;
    }

    // Z1.3 :: dflt ctor
    Vrijeme(int sati = 0, int minute = 0, int sekunde = 0) {
        setSati(sati);
        setMinute(minute);
        setSekunde(sekunde);
    }
    // Z1.4 :: copy ctor
    Vrijeme(const Vrijeme& obj) {
        setSati(obj.getSati());
        setMinute(obj.getMinute());
        setSekunde(obj.getSekunde());
    }

    // Z1.6 :: operator '='
    Vrijeme& operator =(const Vrijeme& obj) {
        if (this != &obj) {
            setSati(obj.getSati());
            setMinute(obj.getMinute());
            setSekunde(obj.getSekunde());
        }
        return *this;
    }

    // Z1.7 :: metoda za provjeru validnosti vrijednosti vremena
    bool isValid() {
        if (getSati() < 0 || getSati() > 23 || getMinute() < 0
            || getMinute() > 59 || getSekunde() < 0 || getSekunde() > 59)
            return false;
        return true;
    }

    // Z1.8 :: metoda za generisanje slucajnog vremena
    static Vrijeme getRandomVrijeme() {
        return Vrijeme(rand() % 24, rand() % 60, rand() % 60);
    }
    // Z1.9 :: dtor
    ~Vrijeme() {
        delete _sati, delete _minute, delete _sekunde;
    }
};

// Z1.10 :: operator '<<'
ostream& operator << (ostream& COUT, const Vrijeme& obj) {
    COUT << obj.getSati() << ":" << obj.getMinute() << ":" << obj.getSekunde();
    return COUT;
}
// Z1.11 :: logicki operatori
bool operator == (const Vrijeme& v1, const Vrijeme& v2) {
    return v1.getSati() == v2.getSati()
        && v1.getMinute() == v2.getMinute()
        && v1.getSekunde() == v2.getSekunde();
}
bool operator != (const Vrijeme& v1, const Vrijeme& v2) {
    return !(v1 == v2);
}
bool operator > (const Vrijeme& v1, const Vrijeme& v2) {
    return v1.getSati() * 3600 + v1.getMinute() * 60 + v1.getSekunde()
            > v2.getSati() * 3600 + v2.getMinute() * 60 + v2.getSekunde();
}
bool operator >= (const Vrijeme& v1, const Vrijeme& v2) {
    return (v1 > v2) || (v1 == v2);
}
bool operator < (const Vrijeme& v1, const Vrijeme& v2) {
    return !(v1 >= v2);
}
bool operator <= (const Vrijeme& v1, const Vrijeme& v2) {
    return !(v1 > v2);
}

// klasa 'DatumVrijeme' javno naslijedjuje klasu 'Vrijeme'
class DatumVrijeme : public Vrijeme {
    unique_ptr<int> _dan;
    unique_ptr<int> _mjesec;
    unique_ptr<int> _godina;
public:
    // Z2.1 :: getteri
    int getDan() const { return (_dan == nullptr) ? 1 : *_dan; }
    int getMjesec() const { return (_mjesec == nullptr) ? 1 : *_mjesec; }
    int getGodina() const { return (_godina == nullptr) ? 2023 : *_godina; }

    // Z2.2 :: setteri 
    void setDan(int dan) {
        if (_dan == nullptr)
            _dan = make_unique<int>();
        *_dan = dan;
    }
    void setMjesec(int mjesec) {
        if (_mjesec == nullptr)
            _mjesec = make_unique<int>();
        *_mjesec = mjesec;
    }
    void setGodina(int godina) {
        if (_godina == nullptr)
            _godina = make_unique<int>();
        *_godina = godina;
    }
    // Z2.3 :: dflt ctor
    DatumVrijeme() {
    }
    // Z2.4 :: user-def ctor
    DatumVrijeme(int dan, int mjesec, int godina, int sati, int minute, int sekunde) :
        Vrijeme(sati, minute, sekunde) {
        setDan(dan);
        setMjesec(mjesec);
        setGodina(godina);
    }
    // Z2.5 :: copy ctor
    DatumVrijeme(const DatumVrijeme& obj) : Vrijeme(obj) {
        setDan(obj.getDan());
        setMjesec(obj.getMjesec());
        setGodina(obj.getGodina());
    }
    // Z2.6 :: operator '='
    DatumVrijeme& operator =(const DatumVrijeme& obj) {
        if (this != &obj) {
            Vrijeme::operator=(obj);
            setDan(obj.getDan());
            setMjesec(obj.getMjesec());
            setGodina(obj.getGodina());
        }
        return *this;
    }
    // Z2.7 :: funkcija za provjeru validnosti objekta DatumVrijeme
    bool isValid() {
        if (!Vrijeme::isValid() || getGodina() < 1 ||
            getMjesec() < Januar || getMjesec() > Decembar ||
            getDan() < 1 || getDan() > 31)
            return false;
        function<bool(int)> isLeap = [](int g) {
            return (g % 4 == 0 && g % 100 != 0) || g % 400 == 0; };
        switch (getMjesec()) {
        case Februar:
            return isLeap(getGodina()) ? getDan() <= 29 : getDan() <= 28;
        case April: case Juni: case Septembar: case Novembar:
            return getDan() <= 30;
        default:
            return getDan() <= 31;
        }
    }
    // Z2.8 Obratiti paznju na validnost novokreiranog objekta (DatumVrijeme) sa slucajnim vrijednostima
    static DatumVrijeme getRandomDatumVrijeme() {
        auto v = Vrijeme::getRandomVrijeme();
        DatumVrijeme dv(1, 1, 2023, v.getSati(), v.getMinute(), v.getSekunde());
        do {
            dv.setDan(rand() % 31 + 1);
            dv.setMjesec(rand() % 12 + 1);
            dv.setGodina(rand() % 2023 + 1);
        } while (!dv.isValid());
        return dv;
    }
    // Z2.9 :: dtor
    ~DatumVrijeme() {
    }
};
// Z2.10 :: operator '<<' :: ispisati podatke o datumu i vremenu
ostream& operator << (ostream& COUT, const DatumVrijeme& obj) {
    COUT << obj.getDan() << "." << obj.getMjesec() << "." << obj.getGodina() << " " << (Vrijeme&)obj;
    return COUT;
}
// Z2.11 :: operator '==' :: uporediti datume i vremena
bool operator == (const DatumVrijeme& d1, const DatumVrijeme& d2) {
    return d1.getDan() == d2.getDan()
        && d1.getMjesec() == d2.getMjesec()
        && d1.getGodina() == d2.getGodina()
        && (Vrijeme&)d1 == (Vrijeme&)d2;
}
bool operator !=(const DatumVrijeme& d1, const DatumVrijeme& d2) {
    return !(d1 == d2);
}
// Z2.12 :: operatori '>', '>=', '<', '<='
bool operator >(const DatumVrijeme& d1, const DatumVrijeme& d2) {
    int total1 = d1.getGodina() * 365 + d1.getMjesec() * 30 + d1.getDan();
    int total2 = d2.getGodina() * 365 + d2.getMjesec() * 30 + d2.getDan();
    if (total1 > total2)
        return true;
    else if (total1 == total2)
        return (Vrijeme&)d1 > (Vrijeme&)d2;
    return false;
}
bool operator >= (const DatumVrijeme& d1, const DatumVrijeme& d2) {
    return (d1 > d2) || (d1 == d2);
}
bool operator < (const DatumVrijeme& d1, const DatumVrijeme& d2) {
    return !(d1 >= d2);
}
bool operator <= (const DatumVrijeme& d1, const DatumVrijeme& d2) {
    return !(d1 > d2);
}

template<class T, int max> //max oznacava velicinu niza
class Array {
    int _trenutno = 0; // trenutno elemenata 
    T* _elementi[max] = { nullptr }; // staticki niz pokazivaca
public:
    // Z3.1 :: getteri
    int getTrenutno() const { return _trenutno; }
    T** getElementi() const { return (T**)_elementi; }

    // Z3.2 :: setteri (u ovom slucaju samo jedna setter funkcija)
    void setElementi(int trenutno, T** elementi = nullptr) {
        for (int i = 0; i < _trenutno; i++) {
            delete _elementi[i]; //brisanje dinamickog objekta
            _elementi[i] = nullptr; //anuliranje i-tog pokazivaca iz niza
        }
        _trenutno = 0;
        if (elementi != nullptr)
            for (int i = 0; i < trenutno; i++)
                add(*elementi[i]);
    }
    // Z3.3 :: funkcija za  dodavanje elementa
    // ukoliko je brojac dosao do kraja niza, onemoguciti dodavanje
    bool add(const T& element) {
        if (getTrenutno() == max)
            return false;
        _elementi[_trenutno++] = new T(element); // copy ctor za klasu 'T'
        return true;
    }

    // Z3.4 :: funkcija za uklanjanje zadnjeg dodanog elementa [ne zaboravite dealokaciju]
    bool removeZadnji() {
        if (getTrenutno() == 0)
            return false;
        delete _elementi[--_trenutno];
        _elementi[_trenutno] = nullptr;
        return true;
    }
    // Z3.5 :: dflt ctor
    Array() {
        setElementi(0);
    }
    // Z3.6 :: copy ctor
    Array(const Array<T, max>& obj) {
        setElementi(obj.getTrenutno(), obj.getElementi());
    }
    // Z3.7 :: operator '='
    Array<T, max>& operator = (const Array<T, max>& obj) {
        if (this != &obj)
            setElementi(obj.getTrenutno(), obj.getElementi());
        return *this;
    }
    // Z3.8 :: operator '[]'
    T& operator [] (int index) const {
        return *_elementi[index];
    }

    // Z3.9 :: metoda 'insertAt'.
    // sprijeciti umetanje ukoliko je brojac dosao do kraja
    // index ne smije biti izvan dozvoljenog opsega vrijednosti
    bool insertAt(int index, T element) {
        if (index < 0 || index >= getTrenutno() || getTrenutno() == max)
            return false;
        for (int i = getTrenutno(); i > index; i--)
            _elementi[i] = _elementi[i - 1];
        _elementi[index] = new T(element);
        _trenutno++;
        return true;
    }

    // Z3.10 :: metoda 'removeAt'.
    // sprijeciti uklanjanje ukoliko je brojac jednak 0
    // index ne smije biti izvan dozvoljenog opsega vrijednosti
    bool removeAt(int index) {
        if (index < 0 || index >= getTrenutno() || getTrenutno() == 0)
            return false;
        // brisanje elementa na lokaciji index
        delete _elementi[index]; // brisanje objekta na kojeg pokazuje pokazivac na lokaciji 'index'
        for (int i = index; i < getTrenutno(); i++)
            _elementi[i] = _elementi[i + 1]; // kopiranje adrese iz jednog pokazivaca u drugi
        _elementi[--_trenutno] = nullptr; // anuliranje zadnjeg pokazivaca u nizu
        return true;
    }

    // Z3.11 :: destruktor
    ~Array() {
        for (int i = 0; i < getTrenutno(); i++)
            delete _elementi[i];
    }
};
// Z3.12 :: operator '<<' za genericku klasu 'Array<T>'
template<class T, int max>
ostream& operator << <>(ostream& COUT, const Array<T, max>& obj) {
    for (int i = 0; i < obj.getTrenutno(); i++)
        COUT << obj[i] << endl;
    return COUT;
}
// Z3.13
template<class T, int max>
void ispis(const Array<T, max>& obj, const char* delimiter = " ") {
    for (int i = 0; i < obj.getTrenutno(); i++) {
        cout << obj[i];
        if (i < obj.getTrenutno() - 1)
            cout << delimiter;
    }
    cout << endl;
}
// Z3.14
template<class T, int max>
bool operator == (const Array<T, max>& arr1, const Array<T, max>& arr2) {
    if (arr1.getTrenutno() != arr2.getTrenutno())
        return false;
    for (int i = 0; i < arr1.getTrenutno(); i++)
        if (arr1[i] != arr2[i])
            return false;
    return true;
}
template<class T, int max>
bool operator != (const Array<T, max>& arr1, const Array<T, max>& arr2) {
    return !(arr1 == arr2);
}
// Z4.0 :: Funkcija za alokaciju pametnog (unique_ptr) pokazivaca na niz karaktera
unique_ptr<char[]> alocirajUnique(const char* tekst) {
    if (tekst == nullptr)
        return nullptr;
    size_t vel = strlen(tekst) + 1;
    unique_ptr<char[]> novi(new char[vel]);
    strcpy_s(novi.get(), vel, tekst);
    return novi;
}

class Osoba {
    unique_ptr<char[]> _ime;
    unique_ptr<char[]> _prezime;
    unique_ptr<DatumVrijeme> _datumRodjenja;
    Spol _spol;
public:
    // Z4.1 :: getteri [za preuzimanje vrijednosti pametnog pokazivaca koristiti funkciju 'get']
    const char* getIme() const { return (_ime.get() == nullptr) ? "" : _ime.get(); }
    const char* getPrezime() const { return (_prezime.get() == nullptr) ? "" : _prezime.get(); }
    DatumVrijeme getDatumRodjenja() const { return (_datumRodjenja == nullptr) ? DatumVrijeme() : *_datumRodjenja; }
    Spol getSpol() const { return _spol; }

    // Z4.2 :: setteri
    void setIme(const char* ime) {
        _ime = alocirajUnique(ime);
    }
    void setPrezime(const char* prezime) {
        _prezime = alocirajUnique(prezime);
    }
    void setDatumRodjenja(DatumVrijeme datumRodjenja) {
        if (_datumRodjenja == nullptr)
            _datumRodjenja = make_unique<DatumVrijeme>();
        *_datumRodjenja = datumRodjenja;
    }
    void setSpol(Spol spol) { _spol = spol; }

    // Z4.2 :: dflt ctor / user-defined ctor
    Osoba(const char* ime = "Jane", const char* prezime = "Joe",
        DatumVrijeme datumRodjenja = DatumVrijeme(), Spol spol = Spol::Zenski) {
        setIme(ime);
        setPrezime(prezime);
        setDatumRodjenja(datumRodjenja);
        setSpol(spol);
    }
    // Z4.3 :: copy ctor
    Osoba(const Osoba& obj) {
        setIme(obj.getIme());
        setPrezime(obj.getPrezime());
        setDatumRodjenja(obj.getDatumRodjenja());
        setSpol(obj.getSpol());
    }
    // Z4.4 :: operator '='
    Osoba& operator = (const Osoba& obj) {
        if (this != &obj) {
            setIme(obj.getIme());
            setPrezime(obj.getPrezime());
            setDatumRodjenja(obj.getDatumRodjenja());
            setSpol(obj.getSpol());
        }
        return *this;
    }
    // Z4.5 :: dtor
    ~Osoba() {
    }
};
// Z4.6 :: operator '<<'
ostream& operator << (ostream& COUT, const Osoba& osoba) {
    COUT << "Ime i prezime: " << osoba.getIme() << " " << osoba.getPrezime() << endl;
    COUT << "Datum rodjenja: " << osoba.getDatumRodjenja() << endl;
    COUT << "Spol: " << ((osoba.getSpol() == Spol::Muski) ? "Muski" : "Zenski") << endl;
    return COUT;
}

// Z4.7 :: operator '==' -- poredjenje
bool operator == (const Osoba& o1, const Osoba& o2) {
    return strcmp(o1.getIme(), o2.getIme()) == 0
        && strcmp(o1.getPrezime(), o2.getPrezime()) == 0
        && o1.getDatumRodjenja() == o2.getDatumRodjenja()
        && o1.getSpol() == o2.getSpol();
}
bool operator != (const Osoba& o1, const Osoba& o2) {
    return !(o1 == o2);
}

class Pjevac : public Osoba {
    const char* _zanr = nullptr;
    Array<const char*, 10> _instrumenti; // niz tekstova
    unique_ptr<char[]> _aktivan; // pokazivac na niz karaktera Npr. "1978 - present"
public:
    // Z5.1 :: getteri
    const char* getZanr() const { return (_zanr == nullptr) ? "" : _zanr; }
    Array<const char*,10> getInstrumenti() const { return _instrumenti; }
    const char* getAktivan()const { return (_aktivan.get() == nullptr) ? "" : _aktivan.get(); }

    // 5.2 :: setteri
    void setZanr(const char* zanr) {
        delete[] _zanr;
        _zanr = alociraj(zanr);
    }
    void setInstrumenti(Array<const char*, 10> instrumenti) {
        _instrumenti = instrumenti; // preklopljeni operator '=' za genericku klasu 'Array<T>'
    }
    void setAktivan(const char* aktivan) {
        _aktivan = alocirajUnique(aktivan);
    }
    // Z5.3 :: dflt ctor
    Pjevac() {
    }
    // Z5.4 :: user-defined ctor
    Pjevac(const char* ime, const char* prezime, DatumVrijeme dv, Spol sp, const char* zanr, const char* aktivan) : Osoba(ime, prezime, dv, sp)
    {
        setZanr(zanr);
        setAktivan(aktivan);
    }
    // Z5.5 :: copy ctor
    Pjevac(const Pjevac& obj) :Osoba(obj)
    {
        setZanr(obj.getZanr());
        setInstrumenti(obj.getInstrumenti());
        setAktivan(obj.getAktivan());
    }
    // Z5.6 :: operator '='
    Pjevac& operator = (const Pjevac& obj) {
        if (this != &obj) {
            (Osoba&)(*this) = obj;
            setZanr(obj.getZanr());
            setInstrumenti(obj.getInstrumenti());
            setAktivan(obj.getAktivan());
        }
        return *this;
    }
    // Z5.7 :: metoda za dodavanje instrumenta (niz karaktera) u Array
    bool dodajInstrument(const char* instrument) {
        return _instrumenti.add(instrument);
    }
    // Z5.8 :: dtor
    ~Pjevac() {
        delete[] _zanr;
    }
};
// Z5.9 :: operator '<<' za ispis podataka o pjevacu
ostream& operator << (ostream& COUT, const Pjevac& pjevac) {
    COUT << (Osoba&)pjevac;
    COUT << "Muzicki zanr: " << pjevac.getZanr() << endl;
    COUT << "Aktivan (od-do): " << pjevac.getAktivan() << endl;
    COUT << "Instrumenti: ";
    ispis(pjevac.getInstrumenti(), ", ");
    return COUT;
}
// Z5.10 :: operator '==' za poredjenje objekata tipa 'Pjevac' po svim vrijednostima
bool operator == (const Pjevac& p1, const Pjevac& p2) {
    return (Osoba&)p1 == (Osoba&)p2
        && strcmp(p1.getZanr(), p2.getZanr())
        && p1.getInstrumenti() == p2.getInstrumenti()
        && strcmp(p1.getAktivan(), p2.getAktivan());
}
bool operator != (const Pjevac& p1, const Pjevac& p2) {
    return !(p1 == p2);
}

class Pjesma {
    const char* _naziv = nullptr;
    char* _tekst = nullptr;
    pair<int, int> _trajanje; // <minute, sekunde> [Po defaultu postaviti na <0,0>]
    unique_ptr<char[]> _tekstopisac; // pokazivac na niz karaktera
    int _trenutnoZanrova = 0;
    char* _zanrovi[5] = { nullptr };
public:
    // Z6.1 :: getteri
    const char* getNaziv() const { return (_naziv == nullptr)? "": _naziv; }
    const char* getTekst() const { return (_tekst == nullptr) ? "" : _tekst; }
    pair<int, int> getTrajanje()const { return _trajanje; }
    const char* getTekstopisac()const { return (_tekstopisac.get() == nullptr)? "": _tekstopisac.get(); }
    int getTrenutno()const { return _trenutnoZanrova; }
    char** getZanrovi() const { return (char**)_zanrovi; }
    const char* getZanr(int index) const { 
        if (index < 0 || index >= getTrenutno())
            return nullptr;
        return _zanrovi[index];
    }


    // Z6.2 :: setteri
    void setNaziv(const char* naziv) {
        delete[] _naziv;
        _naziv = alociraj(naziv);
    }
    void setTekst(const char* tekst) {
        delete[] _tekst;
        _tekst = alociraj(tekst);
    }
    void setTrajanje(pair<int, int> trajanje) {
        _trajanje = trajanje;
    }
    void setTekstopisac(const char* tekstopisac) {
        _tekstopisac = alocirajUnique(tekstopisac);
    }
    void setZanrovi(int trenutno, char** zanrovi = nullptr) {
        for (int i = 0; i < getTrenutno(); i++){
            delete[] _zanrovi[i];
            _zanrovi[i] = nullptr;
        }
        _trenutnoZanrova = 0;
        if (zanrovi != nullptr)
            for (int i = 0; i < trenutno; i++)
                dodajZanr(zanrovi[i]);
    }
    // Z6.3 :: metoda za dodavanje novog zanra u niz '_zanrovi'
    bool dodajZanr(const char* zanr) {
        if (_trenutnoZanrova == size(_zanrovi))
            return false;
        _zanrovi[_trenutnoZanrova++] = alociraj(zanr);
        return true;
    }

    // Z6.4 :: dflt ctor [postaviti '_trajanje' na vrijednosti <0,0>]
    Pjesma(){
        setTrajanje(make_pair(0, 0));
        setZanrovi(0);
    }
    // Z6.5 :: user-defined ctor
    Pjesma(const char* naziv, const char* tekst, pair<int, int> trajanje, const char* tekstopisac){
        setNaziv(naziv);
        setTekst(tekst);
        setTrajanje(trajanje);
        setTekstopisac(tekstopisac);
        setZanrovi(0);
    }
    // Z6.6 :: copy ctor
    Pjesma(const Pjesma& obj){
        setNaziv(obj.getNaziv());
        setTekst(obj.getTekst());
        setTrajanje(obj.getTrajanje());
        setTekstopisac(obj.getTekstopisac());
        setZanrovi(obj.getTrenutno(), obj.getZanrovi());
    }
    // Z6.7 :: operator '='
    Pjesma& operator = (const Pjesma& obj) {
        if (this != &obj) {
            setNaziv(obj.getNaziv());
            setTekst(obj.getTekst());
            setTrajanje(obj.getTrajanje());
            setTekstopisac(obj.getTekstopisac());
            setZanrovi(obj.getTrenutno(), obj.getZanrovi());
        }
        return *this;
    }
    // Z6.8 :: dtor
    ~Pjesma() {
        delete[] _naziv, delete[] _tekst;
        for (int i = 0; i < getTrenutno(); i++)
            delete[] _zanrovi[i];
    }
};
// Z6.9 :: operator '<<' za ispid podataka o objektu tipa 'Pjesma'
ostream& operator << (ostream& COUT, const Pjesma& obj) {
    COUT << "Naziv: " << obj.getNaziv() << endl;
    COUT << "Tekst: " << obj.getTekst() << endl;
    COUT << "Trajanje (mm:ss): " << obj.getTrajanje().first << ":" << obj.getTrajanje().second << endl;
    COUT << "Tekstopisac: " << obj.getTekstopisac() << endl;
    COUT << "Zanrovi: ";
    for (int i = 0; i < obj.getTrenutno(); i++)
        COUT << obj.getZanr(i) << " ";
    COUT << endl;
    return COUT;
}
// Z6.10 :: operator '==' za poredjenje objekata tipa 'Pjesma' po svim vrijednostima
bool operator == (const Pjesma& p1, const Pjesma& p2) {
    if (p1.getTrenutno() != p2.getTrenutno())
        return false;
    for (int i = 0; i < p1.getTrenutno(); i++)
        if (strcmp(p1.getZanr(i), p2.getZanr(i)) != 0)
            return false;
    return strcmp(p1.getNaziv(), p2.getNaziv()) == 0
        && strcmp(p1.getTekst(), p2.getTekst())
        && p1.getTrajanje() == p2.getTrajanje()
        && strcmp(p1.getTekstopisac(), p2.getTekstopisac());
}
bool operator != (const Pjesma& p1, const Pjesma& p2) {
    return !(p1 == p2);
}

class Album {
    char* _naziv = nullptr;
    Pjevac* _pjevac = nullptr;
    Array<Pjesma, 100> _pjesme;
    Array<const char*, 10> _izdavackeKuce;
public:
    // Z7.1 :: getteri
    const char* getNaziv() const { return (_naziv == nullptr)? "" : _naziv; }
    Pjevac getPjevac()const { return (_pjevac == nullptr) ? Pjevac() : *_pjevac;}
    Array<Pjesma, 100> getPjesme() const { return _pjesme; }
    Array<const char*, 10> getIzdavackeKuce() const { return _izdavackeKuce; }

    // Z7.2 :: setteri
    void setNaziv(const char* naziv) {
        delete[] _naziv;
        _naziv = alociraj(naziv);
    }
    void setPjevac(Pjevac pjevac) {
        if (_pjevac == nullptr)
            _pjevac = new Pjevac;
        *_pjevac = pjevac;
    }
    void setPjesme(Array<Pjesma, 100> pjesme){
        _pjesme = pjesme;
    }
    void setIzdavackeKuce(Array<const char*, 10> izdavackeKuce) {
        _izdavackeKuce = izdavackeKuce;
    }

    // Z7.3 :: dflt ctor
    Album() {
    }
    // Z7.4 :: user-defined ctor
    Album(const char* naziv, Pjevac pjevac) {
        setNaziv(naziv);
        setPjevac(pjevac);
    }
    // Z7.5 :: copy ctor
    Album(const Album& obj){
        setNaziv(obj.getNaziv());
        setPjevac(obj.getPjevac());
        setPjesme(obj.getPjesme());
        setIzdavackeKuce(obj.getIzdavackeKuce());
    }
    // Z7.6 :: operator '='
    Album& operator =(const Album& obj) {
        if (this != &obj) {
            setNaziv(obj.getNaziv());
            setPjevac(obj.getPjevac());
            setPjesme(obj.getPjesme());
            setIzdavackeKuce(obj.getIzdavackeKuce());
        }
        return *this;
    }
    // Z7.7 :: operator '+=' za dodavanje pjesme u niz
    bool operator+= (Pjesma novaPjesma) {
        return _pjesme.add(novaPjesma);
    }
    // Z7.8 :: operator '+=' za dodavanje izdavackeKuce u niz
    bool operator+= (const char* izdavackaKuca) {
        return _izdavackeKuce.add(izdavackaKuca);
    }
    // Z7.9 :: dtor
    ~Album() {
        delete[] _naziv;
        delete _pjevac;
    }
};
// Z7.10 :: operator '<<' za ispis podataka o albumu
ostream& operator <<(ostream& COUT, const Album& obj) {
    COUT << "Naziv: " << obj.getNaziv() << endl;
    COUT << "Pjevac: " << endl << obj.getPjevac() << endl;
    COUT << ".............Pjesme ........................." << endl;
    ispis(obj.getPjesme(), "\n");
    COUT << "Izdavacke kuce: " << endl;
    ispis(obj.getIzdavackeKuce(), ", ");
    COUT << endl;
    return COUT;
}
// Z7.11 :: operator '==' za poredjenje objekata tipa 'Album'
bool operator == (const Album& a1, const Album& a2) {
    return strcmp(a1.getNaziv(), a2.getNaziv()) == 0
        && a1.getPjevac() == a2.getPjevac()
        && a1.getPjesme() == a2.getPjesme()
        && a1.getIzdavackeKuce() == a2.getIzdavackeKuce();
}
bool operator !=(const Album& a1, const Album& a2) {
    return !(a1 == a2);
}

void zadatak1() {
    cout << "Generisanje slucajnog vremena: " << endl;
    Vrijeme vrijeme = Vrijeme::getRandomVrijeme();
    cout << vrijeme << endl;
    cout << "User-def ctor: " << endl;
    Vrijeme vrijeme2(vrijeme.getSati(), vrijeme.getMinute(), vrijeme.getSekunde());
    cout << vrijeme2 << endl;
    cout << "Copy ctor: " << endl;
    Vrijeme vrijeme3(vrijeme);
    cout << vrijeme3 << endl;
    cout << "Operator '=': " << endl;
    Vrijeme vrijeme4;
    vrijeme4 = vrijeme;
    cout << vrijeme4 << endl;

    cout << "Testiranje validnosti..." << endl;
    Vrijeme izlazakSunca(5, 48, 0);
    cout << izlazakSunca << " => " << (izlazakSunca.isValid() ? "validno vrijeme" : "nevalidno vrijeme") << endl;
    Vrijeme podne(12, 47, 0);
    cout << podne << " => " << (podne.isValid() ? "validno vrijeme" : "nevalidno vrijeme") << endl;
    Vrijeme zalazakSunca(19, 50, 0);
    cout << zalazakSunca << " => " << (zalazakSunca.isValid() ? "validno vrijeme" : "nevalidno vrijeme") << endl;
    cout << "\nDealokacija" << endl;
}
void zadatak2() {
    cout << "Generisanje slucajnog datuma i vremena: " << endl;
    DatumVrijeme dv = DatumVrijeme::getRandomDatumVrijeme();
    cout << dv << endl;
    cout << "User-def ctor: " << endl;
    DatumVrijeme dv2(dv.getDan(), dv.getMjesec(), dv.getGodina(), dv.getSati(), dv.getMinute(), dv.getSekunde());
    cout << dv2 << endl;
    cout << "Copy ctor: " << endl;
    DatumVrijeme dv3(dv2);
    cout << dv3 << endl;
    cout << "Operator '=': " << endl;
    DatumVrijeme dv4;
    dv4 = dv;
    cout << dv4 << endl;
    cout << endl;
    cout << "Ispis slucajnih vrijednosti: -->" << endl;
    for (int i = 0; i < 15; i++)
        cout << DatumVrijeme::getRandomDatumVrijeme() << "\n\n";
}
void zadatak3() {
    cout << ":::::::::: Array<int,30> :::::::::::\n";
    Array<int, 30> ocjene;
    for (int i = 0; i < 20; i++)
        ocjene.add(rand() % 10 + 1);

    cout << "\nIspis elemenata niza (array-a)." << endl;
    ispis(ocjene, ", ");

    cout << "\nUklanjanje zadnjeg elementa. " << endl;
    ocjene.removeZadnji();
    ispis(ocjene, ", ");

    cout << "\nInsertovanje elementa 10 na lokaciju [1]. " << endl;
    ocjene.insertAt(1, 10);
    ispis(ocjene, ", ");

    cout << "\nInsertovanje elementa 9 na lokaciju [1]. " << endl;
    ocjene.insertAt(1, 9);
    ispis(ocjene, ", ");

    cout << "\nBrisanje elementa na lokaciji [1]. " << endl;
    ocjene.removeAt(1);
    ispis(ocjene, ", ");

    cout << "\nBrisanje elementa na lokaciji [1]. " << endl;
    ocjene.removeAt(1);
    ispis(ocjene, ", ");

    Array<int, 30> ocjene2(ocjene);
    Array<int, 30> ocjene3;
    ocjene3 = ocjene;
    cout << "\nDealokacija..." << endl;
}
void zadatak4() {
    Osoba realDonaldTrump;
    realDonaldTrump.setIme("Donald J.");
    realDonaldTrump.setPrezime("Trump");
    realDonaldTrump.setDatumRodjenja(DatumVrijeme::getRandomDatumVrijeme());
    realDonaldTrump.setSpol(Spol::Muski);
    cout << ">>> Printanje objekta 'realDonaldTrump' <<<" << endl;
    cout << realDonaldTrump << endl;

    Osoba borisJohnson(realDonaldTrump);
    borisJohnson.setIme("Boris");
    borisJohnson.setPrezime("Johnson");
    borisJohnson.setDatumRodjenja(DatumVrijeme::getRandomDatumVrijeme());
    borisJohnson.setSpol(Spol::Muski);
    cout << ">>> Printanje objekta 'borisJohnson' <<<" << endl;
    cout << borisJohnson << endl;
    cout << "Dealokacija" << endl;
}
void zadatak5() {
    Pjevac theRocketMan;
    theRocketMan.setIme("Kim");
    theRocketMan.setPrezime("Jong-un");
    theRocketMan.setDatumRodjenja(DatumVrijeme(32, 12, 1940, 01, 00, 00));
    theRocketMan.setSpol(Spol::Muski);
    theRocketMan.setZanr("K-pop");
    theRocketMan.setAktivan("2011-present");
    theRocketMan.dodajInstrument("bubnjevi");
    theRocketMan.dodajInstrument("bongo");
    theRocketMan.dodajInstrument("klavir");
    cout << ">>> Printanje objekta 'theRocketMan' <<<" << endl;
    cout << theRocketMan << endl;

    cout << ">>> Kreiranje kopije objekta 'kPopPrince'... <<<" << endl;
    Pjevac kPopPrince(theRocketMan);
    cout << "Done." << endl;
    Pjevac sendMeNukes;
    cout << ">>> Kreiranje kopije objekta 'sendMeNukes'... <<<" << endl;
    sendMeNukes = theRocketMan;
    cout << "Done." << endl;
    cout << endl;
    cout << "Dealokacija" << endl;
}
void zadatak6() {
    Pjesma horseWithNoName;
    horseWithNoName.setNaziv("America - A Horse With No Name");
    horseWithNoName.setTekst("On the first part of the journey I was looking at all the life");
    horseWithNoName.setTrajanje(make_pair(4, 7));
    horseWithNoName.setTekstopisac("Dewey Bunnell");
    horseWithNoName.dodajZanr("folk rock");
    horseWithNoName.dodajZanr("soft rock");
    horseWithNoName.dodajZanr("country rock");
    cout << ">>> Printanje objekta 'horseWithNoName' <<< " << endl;
    cout << horseWithNoName << endl;

    cout << ">>> Kreiranje kopije objekta 'gtaSaSong'... <<< " << endl;
    Pjesma gtaSaSong(horseWithNoName.getNaziv(), horseWithNoName.getTekst(), horseWithNoName.getTrajanje(), horseWithNoName.getTekstopisac());
    gtaSaSong.dodajZanr("folk rock");
    gtaSaSong.dodajZanr("soft rock");
    gtaSaSong.dodajZanr("country rock");
    cout << "Done." << endl;

    cout << ">>> Kreiranje kopije objekta 'breakingBadSong'... <<<" << endl;
    Pjesma breakingBadSong(horseWithNoName);
    cout << "Done." << endl;

    cout << ">>> Kreiranje kopije objekta 'joeysFailedAudition'... <<<" << endl;
    Pjesma joeysFailedAudition;
    joeysFailedAudition = horseWithNoName;
    cout << "Done." << endl;
    cout << "Dealokacija" << endl;
}
void zadatak7() {
     Album finalHour;
     finalHour.setNaziv("Face to face");
     finalHour.setPjevac(
         Pjevac("Phil", "Collins", DatumVrijeme(13, 5, 1951, 14, 30, 00), Spol::Muski, "Pop", "1963-2011")
     );
     // Pjesme
     Pjesma inTheAirTonight("In the air tonight", "I can feel it coming in the air tonight...", make_pair(5, 34), "Phil Collins");
     inTheAirTonight.dodajZanr("Experimental pop");
     inTheAirTonight.dodajZanr("Soft rock");
     Pjesma anotherDay("Another day in paradise", "She calls out to the man on the street...", make_pair(4, 40), "Phil Collins");
     anotherDay.dodajZanr("Soft rock");
     Pjesma rainItDown("I Wish It Would Rain Down", "You know I never meant to see you again...", make_pair(4, 11), "Phil Collins");
     rainItDown.dodajZanr("Pop");

     // Dodavanje
     finalHour += inTheAirTonight;
     finalHour += anotherDay;
     finalHour += rainItDown;
     finalHour += "Atlas Music Publishing";
     finalHour += "Concord Music Publising";
     finalHour += "Big Deal Music";
     finalHour += "Bluewater Music";
     cout << finalHour << endl;

     cout << ">>> Kreiranje kopije objekta 'copycat'... <<<" << endl;
     Album copycat(finalHour);
     cout << "Done." << endl;

     cout << ">>> Kreiranje kopije objekta 'imaginationLevelZero'... <<<" << endl;
     Album imaginationLevelZero;
     imaginationLevelZero = finalHour;
     cout << "Done." << endl;
     cout << "Dealokacija" << endl;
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
            cout << "(4) Zadatak 4" << endl;
            cout << "(5) Zadatak 5" << endl;
            cout << "(6) Zadatak 6" << endl;
            cout << "(7) Zadatak 7" << endl;
            cout << "Unesite odgovarajuci broj zadatka za testiranje: -->: ";
            cin >> izbor;
            cout << endl;
        } while (izbor < 1 || izbor > 7);
        switch (izbor) {
        case 1: zadatak1(); cout << "Zadatak 1. Done." << endl; break;
        case 2: zadatak2(); cout << "Zadatak 2. Done." << endl; break;
        case 3: zadatak3(); cout << "Zadatak 3. Done." << endl; break;
        case 4: zadatak4(); cout << "Zadatak 4. Done." << endl; break;
        case 5: zadatak5(); cout << "Zadatak 5. Done." << endl; break;
        case 6: zadatak6(); cout << "Zadatak 6. Done." << endl; break;
        case 7: zadatak7(); cout << "Zadatak 7. Done." << endl; break;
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