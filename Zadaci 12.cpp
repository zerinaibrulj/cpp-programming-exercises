#include<iostream>
#include<vector>
#include<regex>
#include<thread>
#include <mutex>
using namespace std;


enum Pojas { BIJELI, ZUTI, NARANDZASTI, ZELENI, PLAVI, SMEDJI, CRNI };
const int brojTehnika = 6;
const char* NIJE_VALIDNA = "<VRIJEDNOST_NIJE_VALIDNA>";


char* GetNizKaraktera(const char* sadrzaj, bool dealociraj = false) {
	if (sadrzaj == nullptr)return nullptr;
	int vel = strlen(sadrzaj) + 1;
	char* temp = new char[vel];
	strcpy_s(temp, vel, sadrzaj);
	if (dealociraj)
		delete[]sadrzaj;
	return temp;
}

template<class T1, class T2, int max = 10>
class Kolekcija {
private:
	T1* _elementi1[max] = { nullptr };
	T2* _elementi2[max] = { nullptr };
	int* _trenutno = nullptr;

	void SetTrenutno(int vrijednost) {
		if (_trenutno == nullptr)
			_trenutno = new int;
		*_trenutno = vrijednost;
	}
public:
	int GetTrenutno() const { return (_trenutno == nullptr) ? 0 : *_trenutno; }

	T1& GetElement1(int lokacija)const { return *_elementi1[lokacija]; }
	T2& GetElement2(int lokacija)const { return *_elementi2[lokacija]; }

	T1** GetElementi1() const { return (T1**)_elementi1; }
	T2** GetElementi2() const { return (T2**)_elementi2; }

	void SetElementi(int trenutno, T1** elementi1 = nullptr, T2** elementi2 = nullptr) {
		for (int i = 0; i < GetTrenutno(); i++)
		{
			delete _elementi1[i];
			delete _elementi2[i];
			_elementi1[i] = nullptr, _elementi2[i] = nullptr;
		}
		SetTrenutno(0);
		if (elementi1 != nullptr && elementi2 != nullptr)
			for (int i = 0; i < trenutno; i++)
				AddElement(*elementi1[i], *elementi2[i]);
	}

	Kolekcija() {
		SetTrenutno(0);
	}

	Kolekcija(const Kolekcija<T1, T2, max>& obj) {
		SetElementi(obj.GetTrenutno(), obj.GetElementi1(), obj.GetElementi2());
	}

	Kolekcija<T1, T2, max>& operator=(const Kolekcija<T1, T2>& obj) {
		if (this != &obj)
			SetElementi(obj.GetTrenutno(), obj.GetElementi1(), obj.GetElementi2());
		return *this;
	}
	~Kolekcija() {
		for (size_t i = 0; i < GetTrenutno(); i++) {
			delete _elementi1[i]; _elementi1[i] = nullptr;
			delete _elementi2[i]; _elementi2[i] = nullptr;
		}
		delete _trenutno; _trenutno = nullptr;
	}

	void AddElement(T1 el1, T2 el2) {
		if (GetTrenutno() == max)
			throw exception("Dodavanje nije moguce jer je kolekcija puna.");
		_elementi1[GetTrenutno()] = new T1(el1);
		_elementi2[GetTrenutno()] = new T2(el2);
		SetTrenutno(GetTrenutno() + 1);
	}

	void AddElement(T1 el1, T2 el2, int lokacija) {
		if (lokacija < 0 || lokacija >= GetTrenutno() || GetTrenutno() == max)
			return;
		for (int i = GetTrenutno(); i > lokacija; i--) {
			_elementi1[i] = _elementi1[i - 1];
			_elementi2[i] = _elementi2[i - 1];
		}
		_elementi1[lokacija] = new T1(el1);
		_elementi2[lokacija] = new T2(el2);
		SetTrenutno(GetTrenutno() + 1);
	}

	void RemoveAt(int lokacija) {

		if (lokacija < 0 || lokacija >= GetTrenutno() || GetTrenutno() == 0)
			return;
		delete _elementi1[lokacija];
		delete _elementi2[lokacija];
		for (int i = lokacija; i < GetTrenutno(); i++) {
			_elementi1[i] = _elementi1[i + 1];
			_elementi2[i] = _elementi2[i + 1];
		}
		SetTrenutno(GetTrenutno() - 1);
		_elementi1[GetTrenutno()] = nullptr;
		_elementi2[GetTrenutno()] = nullptr;
	}

	T2& operator[](T1 vrijednost) {
		for (int i = 0; i < GetTrenutno(); i++)
			if (GetElement1(i) == vrijednost)
				return GetElement2(i);
		throw exception("Nije pronadjen element sa trazenom vrijednoscu.");
	}


	friend ostream& operator<< (ostream& COUT, const Kolekcija& obj) {
		for (int i = 0; i < obj.GetTrenutno(); i++)
			COUT << obj.GetElement1(i) << " " << obj.GetElement2(i) << endl;
		return COUT;
	}
};
class Datum {
	int* _dan = nullptr, * _mjesec = nullptr, * _godina = nullptr;
public:

	int GetDan() const { return (_dan == nullptr) ? 1 : *_dan; }
	int GetMjesec() const { return (_mjesec == nullptr) ? 1 : *_mjesec; }
	int GetGodina() const { return (_godina == nullptr) ? 2023 : *_godina; }

	void SetDan(int dan) { if (_dan == nullptr) _dan = new int; *_dan = dan; }
	void SetMjesec(int mjesec) { if (_mjesec == nullptr) _mjesec = new int; *_mjesec = mjesec; }
	void SetGodina(int godina) { if (_godina == nullptr) _godina = new int; *_godina = godina; }


	Datum(int dan = 1, int mjesec = 1, int godina = 2000) {
		SetDan(dan);
		SetMjesec(mjesec);
		SetGodina(godina);
	}
	Datum(const Datum& obj) {
		SetDan(obj.GetDan());
		SetMjesec(obj.GetMjesec());
		SetGodina(obj.GetGodina());
	}
	Datum& operator=(const Datum& obj) {
		if (this != &obj) {
			SetDan(obj.GetDan());
			SetMjesec(obj.GetMjesec());
			SetGodina(obj.GetGodina());
		}
		return *this;
	}
	~Datum() {
		delete _dan; _dan = nullptr;
		delete _mjesec; _mjesec = nullptr;
		delete _godina; _godina = nullptr;
	}
	friend ostream& operator<< (ostream& COUT, const Datum& obj) {
		COUT << obj.GetDan() << "." << obj.GetMjesec() << "." << obj.GetGodina();
		return COUT;
	}

	int GetDaysCount() const {
		return GetGodina() * 365 + GetMjesec() * 30 + GetDan();
	}
};

int GetDateDiff(Datum d1, Datum d2) {
	return abs(d1.GetDaysCount() - d2.GetDaysCount());
}

bool operator == (const Datum& d1, const Datum& d2) {
	return d1.GetDaysCount() == d2.GetDaysCount();
}
bool operator != (const Datum& d1, const Datum& d2) {
	return !(d1 == d2);
}

bool operator > (const Datum& d1, const Datum& d2) {
	return d1.GetDaysCount() > d2.GetDaysCount();
}

bool operator < (const Datum& d1, const Datum& d2) {
	return d1.GetDaysCount() < d2.GetDaysCount();
}

class Tehnika {
	char* _naziv = nullptr;
	//int se odnosi na ocjenu u opsegu od 1 – 5, a Datum na datum kada je ocijenjena odredjena tehnika 
	Kolekcija<int, Datum*, brojTehnika>* _ocjene = nullptr;
public:

	const char* GetNaziv()const { return (_naziv == nullptr) ? "" : _naziv; }
	Kolekcija<int, Datum*, brojTehnika> GetOcjene() const {
		if (_ocjene == nullptr)
			return Kolekcija<int, Datum*, brojTehnika>();
		return *_ocjene;
	}

	void SetNaziv(const char* naziv) {
		delete[] _naziv;
		_naziv = GetNizKaraktera(naziv);
	}
	void SetOcjene(Kolekcija<int, Datum*, brojTehnika> ocjene) {
		if (_ocjene == nullptr)
			_ocjene = new Kolekcija<int, Datum*, brojTehnika>;
		else
			for (int i = 0; i < _ocjene->GetTrenutno(); i++)
				delete GetOcjene().GetElement2(i);
		for (int i = 0; i < ocjene.GetTrenutno(); i++)
			_ocjene->AddElement(ocjene.GetElement1(i), new Datum(*ocjene.GetElement2(i)));
	}

	Tehnika(const char* naziv) {
		SetNaziv(naziv);
		SetOcjene(Kolekcija<int, Datum*, brojTehnika>());
	}

	Tehnika(const Tehnika& obj) {
		SetNaziv(obj.GetNaziv());
		SetOcjene(obj.GetOcjene());
	}

	Tehnika& operator=(const Tehnika& obj) {
		if (this != &obj) {
			SetNaziv(obj.GetNaziv());
			SetOcjene(obj.GetOcjene());
		}
		return *this;
	}

	/*svaka tehnika moze imati vise ocjena tj. moze se polagati u vise navrata.
		-   razmak izmedju polaganja dvije tehnike mora biti najmanje 3 dana
		-   nije dozvoljeno dodati ocjenu sa ranijim datumom u odnosu na vec evidentirane (bez obzira sto je stariji od 3 dana)
	*/
	bool AddOcjena(int ocjena, Datum& datumO) {
		int trenutnoOcjena = GetOcjene().GetTrenutno();
		if (trenutnoOcjena > 0)
		{
			Datum zadnjiDodani = *GetOcjene().GetElement2(trenutnoOcjena - 1);
			if (datumO < zadnjiDodani)
				return false;
			if (GetDateDiff(datumO, zadnjiDodani) < 3)
				return false;
		}
		_ocjene->AddElement(ocjena, new Datum(datumO));
		return true;
	}

	float GetProsjecnaOcjena() const {
		if (GetOcjene().GetTrenutno() == 0)
			return 0.0f;
		float prosjek = 0.0f;
		for (int i = 0; i < GetOcjene().GetTrenutno(); i++)
			prosjek += GetOcjene().GetElement1(i);
		return prosjek / GetOcjene().GetTrenutno();
	}

	~Tehnika() {
		delete[] _naziv;
		for (int i = 0; i < GetOcjene().GetTrenutno(); i++)
			delete GetOcjene().GetElement2(i);
		delete _ocjene;
	}
	char* GetNaziv() { return _naziv; }
	Kolekcija<int, Datum*, brojTehnika>& GetOcjene() { return *_ocjene; }


	friend ostream& operator <<(ostream& COUT, const Tehnika& obj) {
		COUT << "Naziv tehnike: " << obj.GetNaziv() << endl;
		for (int i = 0; i < obj.GetOcjene().GetTrenutno(); i++)
			COUT << "Ocjena: " << obj.GetOcjene().GetElement1(i) << " Datum: " << *obj.GetOcjene().GetElement2(i) << endl;
		COUT << "Prosjecna ocjena (za tehniku): " << obj.GetProsjecnaOcjena() << endl;
		return COUT;
	}
	friend bool operator == (const Tehnika& t1, const Tehnika& t2) {
		if (strcmp(t1.GetNaziv(), t2.GetNaziv()) != 0)
			return false;
		if (t1.GetOcjene().GetTrenutno() != t2.GetOcjene().GetTrenutno())
			return false;
		for (int i = 0; i < t1.GetOcjene().GetTrenutno(); i++)
		{
			if (t1.GetOcjene().GetElement1(i) != t2.GetOcjene().GetElement1(i)
				|| *t1.GetOcjene().GetElement2(i) != *t2.GetOcjene().GetElement2(i)
				)
				return false;
		}
		return true;
	}
};



class Polaganje {
	Pojas _pojas;
	vector<Tehnika*> _polozeneTehnike;
public:

	Pojas GetPojas() const { return _pojas; }
	vector<Tehnika*> GetTehnike() const { return _polozeneTehnike; }

	void SetPojas(Pojas p) {
		_pojas = p;
	}
	void SetPolozeneTehnike(vector <Tehnika*> polozeneTehnike) {
		for (auto& tehnika : _polozeneTehnike)
			delete tehnika;
		_polozeneTehnike.clear();
		for (auto& tehnika : polozeneTehnike)
			_polozeneTehnike.push_back(new Tehnika(*tehnika));
	}

	Polaganje(Pojas pojas = BIJELI) {
		SetPojas(pojas);
	}
	Polaganje(const Polaganje& obj) {
		SetPojas(obj.GetPojas());
		SetPolozeneTehnike(obj.GetTehnike());
	}
	Polaganje& operator=(const Polaganje& obj) {
		if (this != &obj) {
			SetPojas(obj.GetPojas());
			SetPolozeneTehnike(obj.GetTehnike());
		}
		return *this;
	}

	void AddTehniku(Tehnika t) {
		_polozeneTehnike.push_back(new Tehnika(t));
	}


	~Polaganje() {
		for (auto& tehnika : _polozeneTehnike)
			delete tehnika;
		_polozeneTehnike.clear();
	}


	friend ostream& operator<< (ostream& COUT, const Polaganje& obj) {
		COUT << "Pojas:" << obj.GetPojas() << endl;
		for (size_t i = 0; i < obj.GetTehnike().size(); i++)
			COUT << *obj.GetTehnike()[i];
		return COUT;
	}

	float GetProsjecnaOcjenaZaPojas() const {
		if (GetTehnike().size() == 0)
			return 0.0f;
		float suma = 0.0;
		int brojOcjena = 0;
		for (int t = 0; t < GetTehnike().size(); t++)
		{
			for (int i = 0; i < GetTehnike()[t]->GetOcjene().GetTrenutno(); i++)
			{
				suma += GetTehnike()[t]->GetOcjene().GetElement1(i);
				brojOcjena++;
			}
		}
		if (brojOcjena == 0)
			return 0.0f;
		return suma / brojOcjena;
	}
};
/*
	za autentifikaciju svaki korisnik mora posjedovati lozinku koja sadrzi:
	-   najmanje 7 znakova
	-   velika i mala slova
	-   najmanje jedan broj
	-   najmanje jedan specijalni znak
	za provjeru validnosti lozinke koristiti globalnu funkciju ValidirajLozinku, a unutar nje regex metode.
	validacija lozinke se vrsi unutar konstruktora klase Korisnik, a u slucaju da nije validna
	postaviti je na podrazumijevanu vrijednost: <VRIJEDNOST_NIJE_VALIDNA>
*/
bool ValidirajLozinku(string lozinka) {
	return regex_search(lozinka, regex("(?=.{7,})(?=.*[A-Z]{1,})(?=.*[a-z]{1,})(?=.*\\d{1,})(?=.*\\W{1,})"));
}

class Korisnik {
	char* _imePrezime = nullptr;
	string _emailAdresa = "";
	string _lozinka = "";
public:

	string GetEmail() const { return _emailAdresa; }
	string GetLozinka() const { return _lozinka; }
	char* GetImePrezime() const { return (_imePrezime == nullptr) ? (char*)"" : _imePrezime; }


	void SetImePrezime(const char* imePrezime) {
		delete[] _imePrezime;
		_imePrezime = GetNizKaraktera(imePrezime);
	}

	void SetEmail(string email) {
		_emailAdresa = email;
	}
	void SetLozinka(string lozinka) {
		_lozinka = ValidirajLozinku(lozinka) ? lozinka : NIJE_VALIDNA;
	}

	Korisnik(const char* imePrezime, string emailAdresa, string lozinka)
	{
		SetImePrezime(imePrezime);
		SetEmail(emailAdresa);
		SetLozinka(lozinka);
	}

	Korisnik(const Korisnik& obj) {
		SetImePrezime(obj.GetImePrezime());
		SetEmail(obj.GetEmail());
		SetLozinka(obj.GetLozinka());
	}

	Korisnik& operator = (const Korisnik& obj) {
		if (this != &obj) {
			SetImePrezime(obj.GetImePrezime());
			SetEmail(obj.GetEmail());
			SetLozinka(obj.GetLozinka());
		}
		return *this;
	}

	virtual ~Korisnik() { delete[] _imePrezime; }

};

mutex cuvar;

class KaratePolaznik : public Korisnik {
	vector<Polaganje> _polozeniPojasevi;
public:



	KaratePolaznik(const char* imePrezime, string emailAdresa, string lozinka) : Korisnik(imePrezime, emailAdresa, lozinka) {
		for (int i = 0; i <= brojTehnika; i++) {
			Pojas pojas = (Pojas)i;
			_polozeniPojasevi.push_back(Polaganje(pojas));
		}
	}

	KaratePolaznik(const KaratePolaznik& obj) : Korisnik(obj), _polozeniPojasevi(obj._polozeniPojasevi) {
	}

	KaratePolaznik& operator = (const KaratePolaznik& obj) {
		if (this != &obj) {
			Korisnik::operator=(obj);
			_polozeniPojasevi = obj._polozeniPojasevi;
		}
		return *this;
	}

	~KaratePolaznik() {
		cout << crt << "DESTRUKTOR -> KaratePolaznik" << crt;
	}

	/*
	sve tehnike na nivou jednog pojasa (ZUTI, ZELENI ... ) se evidentiraju unutar istog objekta tipa Polaganje,
	tom prilikom onemoguciti:
	- dodavanje istih (moraju biti identicne vrijednosti svih atributa) tehnika na nivou jednog pojasa,
	- dodavanje tehnika za visi pojas ako prethodni pojas nema evidentirane najmanje 3 tehnike ili nema prosjecnu ocjenu svih tehnika vecu od3.5
	(onemoguciti dodavanje tehnike za NARANDZASTI ako ne postoji najmanje 3 tehnike za ZUTI pojas ili njihov prosjek nije veci od 3.5)
	funkcija vraca true ili false u zavisnosti od (ne)uspjesnost izvrsenja
	*/
	bool AddTehniku(Pojas pojas, Tehnika tehnika) {
		if (pojas == BIJELI)
			return false;
		//izgled vektora '_polozeniPojasevi' --->
		// 0: objekt Polaganje {pojas: BIJELI, tehnike: <empty>}
		// 1: objekt Polaganje {pojas:ZUTI, tehnike : {...}}
		// 2: objekt Polaganje {pojas:NARANDZASTI, tehnike : {...}}
		// 3: objekt Polaganje {pojas:ZELENI, tehnike : {...}}
		// 4: objekt Polaganje {pojas:PLAVI, tehnike : {...}}
		// 5: objekt Polaganje {pojas:SMEDJI, tehnike : {...}}
		// 6: objekt Polaganje {pojas:CRNI, tehnike : {...}}

		if (_polozeniPojasevi[pojas - 1].GetPojas() != BIJELI) {
			if (_polozeniPojasevi[pojas - 1].GetTehnike().size() < 3)
				return false;
			if (_polozeniPojasevi[pojas - 1].GetProsjecnaOcjenaZaPojas() < 3.5f)
				return false;
		}
		for (int i = 0; i < _polozeniPojasevi[pojas].GetTehnike().size(); i++)
		{
			if (*_polozeniPojasevi[pojas].GetTehnike()[i] == tehnika) //trazenje tehnike u postojecoj
				return false;
		}
		_polozeniPojasevi[pojas].AddTehniku(tehnika);
		thread thr(&KaratePolaznik::PosaljiEmail, this, tehnika, pojas);
		thr.join();
		return true;
	}
	/*nakon evidentiranja tehnike na bilo kojem pojasu kandidatu se salje email sa porukom:
	FROM:info@karate.ba
	TO: emailKorisnika
	Postovani ime i prezime, evidentirana vam je thenika X za Y pojas. Dosadasnji uspjeh (prosjek ocjena)
	na pojasu Y iznosi F, a ukupni uspjeh (prosjek ocjena) na svim pojasevima iznosi Z.
	Pozdrav.
	KARATE Team.
	slanje email poruka implemenitrati koristeci zasebne thread-ove.
	*/
	void PosaljiEmail(Tehnika t, Pojas p)
	{
		cuvar.lock();
		cout << "FROM:info@karate.ba" << endl;
		cout << "TO: " << GetEmail();
		cout << " Postovani " << GetImePrezime() << "evidentirana vam je tehnnika "
			<< t.GetNaziv() << "za " << p << " pojas " << endl;

		cout << "Dosadasnji uspjeh na pojasu " << p << " iznosi"
			<< _polozeniPojasevi[p].GetProsjecnaOcjenaZaPojas() << "a ukupni uspjeh (prosjek ocjena) na svim pojasevima izosi "
			<< GetProsjekZaSvePojaseve() << endl;
		cout << "Pozdrav." << endl;
		cout << "KARATE Team" << endl;
		cuvar.unlock();
	}

	float GetProsjekZaSvePojaseve() const {
		if (_polozeniPojasevi.size() == 0)
			return 0;
		float prosjek = 0.0f;
		for (int i = 0; i < _polozeniPojasevi.size(); i++)
		{
			prosjek += _polozeniPojasevi[i].GetProsjecnaOcjenaZaPojas();
		}
		return prosjek / _polozeniPojasevi.size();
	}


	friend ostream& operator<< (ostream& COUT, KaratePolaznik& obj) {
		COUT << obj.GetImePrezime() << " " << obj.GetEmail() << " " << obj.GetLozinka() << endl;
		for (size_t i = 0; i < obj._polozeniPojasevi.size(); i++)
			COUT << obj._polozeniPojasevi[i];
		return COUT;
	}
	vector<Polaganje>& GetPolozeniPojasevi() { return _polozeniPojasevi; }
};



void main() {

	Datum   datum19062020(19, 6, 2020),
		datum20062020(20, 6, 2020),
		datum30062020(30, 6, 2020),
		datum05072020(5, 7, 2020);

	int kolekcijaTestSize = 10;

	Kolekcija<int, int> kolekcija1;
	for (int i = 0; i < kolekcijaTestSize; i++)
		kolekcija1.AddElement(i, i);
	cout << kolekcija1 << endl;
	try {
		kolekcija1.AddElement(11, 11);
	}
	catch (exception& err) {
		cout << crt << "Greska -> " << err.what() << crt;
	}
	cout << kolekcija1 << crt;
	kolekcija1.RemoveAt(2);
	cout << kolekcija1 << crt;
	kolekcija1.AddElement(9, 9, 2);
	cout << kolekcija1 << crt;
	Kolekcija<int, int> kolekcija2 = kolekcija1;
	cout << kolekcija1 << crt;
	//na osnovu vrijednosti T1 mijenja vrijednost T2. 
	kolekcija1[9] = 2;
	cout << "Nakon promjene vrijednosti: " << endl;
	cout << kolekcija1 << crt;

	Tehnika choku_zuki("choku_zuki"),
		gyaku_zuki("gyaku_zuki"),
		kizami_zuki("kizami_zuki"),
		oi_zuki("oi_zuki");
	if (choku_zuki.AddOcjena(1, datum19062020))
		cout << "Ocjena evidentirana!" << endl;
	if (!choku_zuki.AddOcjena(5, datum20062020))
		cout << "Ocjena NIJE evidentirana!" << endl;
	if (choku_zuki.AddOcjena(5, datum30062020))
		cout << "Ocjena evidentirana!" << endl;

	/* ispisuje: naziv tehnike, ocjene (zajedno sa datumom) i prosjecnu ocjenu za tu tehniku
	   ukoliko tehnika nema niti jednu ocjenu prosjecna treba biti 0*/
	cout << choku_zuki << endl;

	if (ValidirajLozinku("john4Do*e"))
		cout << "OK" << crt;
	if (!ValidirajLozinku("john4Doe"))
		cout << "Specijalni znak?" << crt;
	if (!ValidirajLozinku("jo*4Da"))
		cout << "7 znakova?" << crt;
	if (!ValidirajLozinku("4jo-hnoe"))
		cout << "Veliko slovo?" << crt;
	if (ValidirajLozinku("@john2Doe"))
		cout << "OK" << crt;

	Korisnik* jasmin = new KaratePolaznik("Jasmin Azemovic", "jasmin@karate.ba", "j@sm1N*");
	Korisnik* adel = new KaratePolaznik("Adel Handzic", "adel@edu.karate.ba", "4Ade1*H");
	Korisnik* emailNijeValidan = new KaratePolaznik("John Doe", "john.doe@google.com", "johndoe");

	KaratePolaznik* jasminPolaznik = dynamic_cast<KaratePolaznik*>(jasmin);

	if (jasminPolaznik != nullptr) {
		if (jasminPolaznik->AddTehniku(ZUTI, gyaku_zuki))
			cout << "Tehnika uspjesno dodan!" << crt;
		//ne treba dodati kizami_zuki jer ne postoje evidentirane 3 tehnike za ZUTI pojas
		if (!jasminPolaznik->AddTehniku(NARANDZASTI, kizami_zuki))
			cout << "Tehnika NIJE uspjesno dodana!" << crt;
		if (jasminPolaznik->AddTehniku(ZUTI, choku_zuki))
			cout << "Tehnika uspjesno dodan!" << crt;
		//ne treba dodati choku_zuki jer je vec dodana za zuti pojas
		if (!jasminPolaznik->AddTehniku(ZUTI, choku_zuki))
			cout << "Tehnika NIJE uspjesno dodana!" << crt;

		//ispisuje sve dostupne podatke o karate polazniku
		cout << *jasminPolaznik << crt;
	}
	delete jasmin;
	delete adel;
	delete emailNijeValidan;
	cin.get();
	system("pause>0");
}