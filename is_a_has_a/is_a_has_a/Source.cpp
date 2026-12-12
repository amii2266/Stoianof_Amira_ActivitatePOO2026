#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

//clasa de baza 
class Carte {
private:
	char* titlu;
	float pret;
	int nrPagini;
	const int id;
	static int contor;
public:
	//constructor fara parametri
	Carte() : id(contor++) {
		this->titlu = new char[strlen("necunoscut") + 1];
		strcpy(this->titlu, "necunoscut");
		this->pret = 0;
		this->nrPagini = 0;
	}
	//constr cu par
	Carte(const char* titlu, float pret, int nrPagini) :id(contor++) {
		this->titlu = new char[strlen(titlu) + 1];
		strcpy(this->titlu, titlu);
		this->pret = pret;
		this->nrPagini = nrPagini;
	}
	//constr de copy
	Carte(const Carte& c) :id(contor++) {
		this->titlu = new char[strlen(c.titlu) + 1];
		strcpy(this->titlu, c.titlu);
		this->pret = c.pret;
		this->nrPagini = c.nrPagini;
	}
	//destructor
	~Carte() {
		if (this->titlu != NULL) {
			delete[]this->titlu;
		}
	}
	//op =
	Carte& operator=(const Carte& c) {
		if (this != &c) {
			if (this->titlu != NULL) {
				delete[]this->titlu;
			}
			this->titlu = new char[strlen(c.titlu) + 1];
			strcpy(this->titlu, c.titlu);
			this->pret = c.pret;
			this->nrPagini = c.nrPagini;
		}
		return *this;
	}
	//getteri utili
	float getPret() { return this->pret; }
	int getNrPagini() {
		return this->nrPagini;
	}
	char* getTitlu() {
		return this->titlu;
	}
	//op + aduna pretul a doua carti
	Carte operator+(const Carte& c) {
		Carte rez = *this;
		rez.pret = this->pret + c.pret;
		return rez;
	}
	//op += creste pretul
	Carte& operator +=(float val) {
		this->pret += val;
		return *this;
	}
	//op ++ prefixat
	Carte& operator++() {
		this->nrPagini++;
		return *this;
	}
	//op ++ postfixat
	Carte operator++(int) {
		Carte copie = *this;
		this->nrPagini++;
		return copie;
	}
	//op ! verif daca pretul este 0
	bool operator!() {
		return this->pret == 0;
	}
	//op <<
	friend ostream& operator<<(ostream& out, Carte& c) {
		out << "id: " << c.id << endl;
		out << "titlu: " << c.titlu << endl;
		out << "pret: " << c.pret << endl;
		out << "nr pag: " << c.nrPagini << endl;
		return out;
	}
};
int Carte::contor = 0;

//relatia is-a mostenire--CarteAudio ESTE O Carte
class CarteAudio : public Carte {
private:
	int durataMinute;
	string narator;
public:
	//constr fara par->apeleaza Carte()
	CarteAudio() :Carte() {
		this->durataMinute = 0;
		this->narator = "necunoscut";
	}
	//constr cu par, apeleaza Carte(.....)
	CarteAudio(const char* titlu, float pret, int nrPagini, int durataMinute, string narator)
		: Carte(titlu, pret, nrPagini) {
		this->durataMinute = durataMinute;
		this->narator = narator;
	}
	//constr de copy
	CarteAudio(const CarteAudio& ca) : Carte(ca) {
		this->durataMinute = ca.durataMinute;
		this->narator = ca.narator;
	}
	//op =
	CarteAudio& operator =(const CarteAudio& ca) {
		if (this != &ca) {
			Carte::operator=(ca);
			this->durataMinute = ca.durataMinute;
			this->narator = ca.narator;
		}
		return *this;
	}
	//destructor
	~CarteAudio() {

	}
	//op +=(adauga minute la durata audip)
	CarteAudio& operator +=(int minute) {
		this->durataMinute += minute;
		return *this;
	}
	//op <<
	friend ostream& operator<<(ostream& out, CarteAudio& ca) {
		out << (Carte&)ca<<endl;
		out << "Durata: " << ca.durataMinute<<endl;
		out << "narator: " << ca.narator<<endl;
		return out;
	}

};
//RELATIA HAS-A COMPUNERE--BIBLIOTECA ARE UN VECTOR DE CARTE
class Biblioteca {
private:
	string nume;
	int nrCarti;
	Carte* carti;
public:
	//constr fara par
	Biblioteca() {
		this->nume = "Biblioteca centrala";
		this->nrCarti = 0;
		this->carti = NULL;
	}
	//constr cu par cu verificari
	Biblioteca(string nume, int nrCarti, const Carte* carti) {
		this->nume = nume;
		if (nrCarti >= 0 && carti != NULL) {
			this->nrCarti = nrCarti;
			this->carti = new Carte[nrCarti];
			for (int i = 0;i < nrCarti;i++) {
				this->carti[i] = carti[i];
			}
		}
		else {
			this->nrCarti = 0;
			this->carti = NULL;
		}
	}
	//constr de copy
	Biblioteca(const Biblioteca& b) {
		this->nume = b.nume;
		if (b.nrCarti >= 0 && b.carti != NULL) {
			this->nrCarti = b.nrCarti;
			this->carti = new Carte[b.nrCarti];
			for (int i = 0;i < b.nrCarti;i++) {
				this->carti[i] = b.carti[i];
			}
		}
		else {
			this->nrCarti = 0;
			this->carti = NULL;
		}
	}
	//destructor
	~Biblioteca() {
		if (this->carti != NULL) {
			delete[]this->carti;
		}
	}
	//op =
	Biblioteca& operator=(const Biblioteca& b) {
		if (this != &b) {
			if (this->carti != NULL) {
				delete[]this->carti;
			}
			this->nume = b.nume;
			if (b.nrCarti >= 0 && b.carti != NULL) {
				this->nrCarti = b.nrCarti;
				this->carti = new Carte[b.nrCarti];
				for (int i = 0;i < b.nrCarti;i++) {
					this->carti[i] = b.carti[i];
				}
			}
			else {
				this->nrCarti = 0;
				this->carti = NULL;
			}
		}
		return *this;
	}
	//op+= adauga o Carte in vectorul dinamic
	Biblioteca& operator+=(const Carte& c) {
		//p1: alocam memorie pt vector nou
		Carte* aux = new Carte[this->nrCarti + 1];
		//p2:copiem in aux vecorul vechi
		for (int i = 0;i < this->nrCarti;i++) {
			aux[i] = this->carti[i];
		}
		aux[this->nrCarti] = c;
		//p3:dezalocam
		if (this->carti != NULL) {
			delete[]this->carti;
		}
		this->carti = aux;
		this->nrCarti++;
		return *this;
	}
	//op [], vectorul e de tip Carte deci tipul op este carte
	Carte& operator[](int poz) {
		if (poz >= 0 && poz < this->nrCarti) {
			return this->carti[poz];
		}

	}
	//metoda de calcul pt has-a
	float calculeazaTotal() {
		float total = 0;
		for (int i = 0;i < this->nrCarti;i++) {
			total += this->carti[i].getPret();
		}
		return total;
	}
	//op <<
	friend ostream& operator<<(ostream& out, const Biblioteca& b) {
		out << b.nume << endl;
		out << b.nrCarti << endl;
		for (int i = 0; i < b.nrCarti; i++) {
			out << b.carti[i] << endl;
		}
		return out;
	}
};
int main() {
	Carte c;
	cout << c << endl;
	Carte c1("Dune", 40, 600);
	Carte c2("Ion", 50, 300);
	cout << c1 << endl;
	cout << c2 << endl;
	c1 += 10.0; // creste pretul cu 10
	++c2;       // creste nrPagini cu 10
	Carte c3 = c1 + c2;
	cout << "c1 dupa += 10: " << c1 << endl;
	cout << "c2 dupa ++: " << c2 << endl;
	cout << "c3 (c1 + c2): " << c3 << endl;
	CarteAudio ca1("Solaris", 45.0, 280, 540, "Victor Rebengiuc");
	CarteAudio ca2 = ca1; // apel copy constructor
	ca2 += 60;            // adauga 60 minute
	cout << "ca1: " << ca1 << endl;
	cout << "ca2 (copie + 60 min): " << ca2 << endl;
	Biblioteca bib;
	bib += c1;
}
