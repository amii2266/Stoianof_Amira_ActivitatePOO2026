#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

class Produs {
private:
	char* denumire;
	string categorie;
	float pret;
	int nrLoturi;
	int* cantitatiLoturi;
	const int id;
	static int contor;
public:
	Produs():id(contor++) {
		this->denumire = new char[strlen("necunoscut") + 1];
		strcpy(this->denumire, "necunoscut");
		this->categorie = "general";
		this->pret = 0;
		this->nrLoturi = 0;
		this->cantitatiLoturi = NULL;
	}
	Produs(const char* denumire, string categorie, float pret, int nrLoturi, const int* cantitatiLoturi) :id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->categorie = categorie;
		this->pret = pret;
		this->nrLoturi = nrLoturi;
		//verificare
		if (nrLoturi > 0 && cantitatiLoturi != NULL) {
			this->cantitatiLoturi = new int[nrLoturi];
			for (int i = 0;i < nrLoturi;i++) {
				this->cantitatiLoturi[i] = cantitatiLoturi[i];
			}
		}
		else {
			this->nrLoturi = 0;
			this->cantitatiLoturi = NULL;
		}
	}
	Produs(const Produs& p) :id(contor++) {
		this->denumire = new char[strlen(p.denumire) + 1];
		strcpy(this->denumire, p.denumire);
		this->categorie = p.categorie;
		this->pret = p.pret;
		this->nrLoturi = p.nrLoturi;
		//verificare
		if (p.nrLoturi > 0 && p.cantitatiLoturi != NULL) {
			this->cantitatiLoturi = new int[p.nrLoturi];
			for (int i = 0;i < p.nrLoturi;i++) {
				this->cantitatiLoturi[i] = p.cantitatiLoturi[i];
			}
		}
		else {
			this->nrLoturi = 0;
			this->cantitatiLoturi = NULL; 
		}
	}
	~Produs() {
		if (this->denumire != NULL) {
			delete[]this->denumire;
		}
		if (this->cantitatiLoturi != NULL) {
			delete[]this->cantitatiLoturi;
		}
	}
	//operatorul =
	Produs& operator=(const Produs& p) {
		if (this != &p) {
			if (this->denumire != NULL) {
				delete[]this->denumire;
			}
			if (this->cantitatiLoturi != NULL) {
				delete[]this->cantitatiLoturi;
			}
			this->denumire = new char[strlen(p.denumire) + 1];
			strcpy(this->denumire, p.denumire);
			this->categorie = p.categorie;
			this->pret = p.pret;
			this->nrLoturi = p.nrLoturi;
			//verificare
			if (p.nrLoturi > 0 && p.cantitatiLoturi != NULL) {
				this->cantitatiLoturi = new int[p.nrLoturi];
				for (int i = 0;i < p.nrLoturi;i++) {
					this->cantitatiLoturi[i] = p.cantitatiLoturi[i];
				}
			}
			else {
				this->nrLoturi = 0;
				this->cantitatiLoturi = NULL;
			}
		}
		return *this;
	}
	//getter pt denumire
	char* getDenumire() {
		return this->denumire;
	}
	//setter pt denumire, prima oara dezaloc, punem param numenou, si aloc
	void setDenumire(const char* denumire) {
		if (this->denumire != NULL) {
			delete[]this->denumire;
		}
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
	}
	//getter categorie
	string getCategorie() {
		return this->categorie;
	}
	//setter categorie
	void setCategorie(string categorie) {
		if (categorie.length()) {
			this->categorie = categorie;
		}
	}
	float getPret() {
		return this->pret;
	}
	void setPret(float pret) {
		if (pret>0) {
			this->pret = pret;

		}
	}
	//getter si setter pt vector
	int* getCantitateLoturi() {
		return this->cantitatiLoturi;
	}
	void setCantitatoLoturi(const int* cantitatiLoturi, int nrLoturi) {
		//prima oara dezalocam dupa care punem constructorul cu parametri
		if (this->cantitatiLoturi != NULL) {
			delete[]this->cantitatiLoturi;
		}
		if (nrLoturi > 0 && cantitatiLoturi != NULL) {
			this->nrLoturi = nrLoturi;
			this->cantitatiLoturi = new int[nrLoturi];
			for (int i = 0;i < nrLoturi;i++) {
				this->cantitatiLoturi[i] = cantitatiLoturi[i];
			}
		}
		else {
			this->nrLoturi = 0;
			this->cantitatiLoturi = NULL;
		}
	}
	//op + ob plus ob
	Produs operator+(const Produs& p) {
		Produs copie = *this;
		copie.pret = this->pret + p.pret;
		return copie;
	}
	//op +, ob+nr
	Produs operator+(float val) {
		Produs copie = *this;
		copie.pret = this->pret + val;
		return copie;
	}
	friend Produs operator+(float val, const Produs& p) {
		Produs copie = p;
		copie.pret = p.pret + val;
		return copie;
	}
	//op +=, adauga o valoare
	Produs& operator+=(float val) {
		this->pret += val;
		return *this;
	}
	//op ++ [refizat
	Produs& operator++() {
		this->pret++;
		return*this;
	}
	//op ++ postfixat
	Produs operator++(int) {
		Produs copie = *this;
		this->pret++;
		return copie;
	}
	//op de cast la int, intoarce suma tuturor cantitatilor
	explicit operator int() {
		int s = 0;
		for (int i=0;i < this->nrLoturi;i++) {
			s += this->cantitatiLoturi[i];
		}
		return s;
	}
	//op []
	int& operator[](int index) {
		if (index > 0 && index <= this->nrLoturi) {
			return this->cantitatiLoturi[index];
		}
	}
	//op!=
	bool operator!=(const Produs& p) {
		return (*this != p);
	}
	//op << la consola
	friend ostream& operator<<(ostream& out, const Produs& p) {
		out << "Denumire: " << p.denumire << endl;
		out << "Categorie: " << p.categorie << endl;
		out << "Pret unitar: " << p.pret << endl;
		out << "Nr loturi: " << p.nrLoturi << endl;
		out << "Cantitati loturi: ";
		for (int i = 0; i < p.nrLoturi; i++) {
			out << p.cantitatiLoturi[i] << " ";
		}
		out << endl;
		return out;
	}
	//op >> cosola
	friend istream& operator>>(istream& in, Produs& p) {
		char buffer[100];
		in >> buffer;
		if (p.denumire != NULL) {
			delete[]p.denumire;
		}
		p.denumire = new char[strlen(buffer) + 1];
		strcpy(p.denumire, buffer);
		in >> p.categorie;
		in >> p.pret;
		if (p.cantitatiLoturi != NULL) {
			delete[]p.cantitatiLoturi;
		}
		in >> p.nrLoturi;
		for (int i = 0;i < p.nrLoturi;i++) {
			in >> p.cantitatiLoturi[i];
		}
		return in;
	}
  //ob<< fisiere text
	friend ofstream& operator<<(ofstream& out, const Produs& p) {
		out << p.denumire << endl;
		out << p.categorie << endl;
		out << p.pret << endl;
		out << p.nrLoturi << endl;
		for (int i = 0; i < p.nrLoturi; i++) {
			out << p.cantitatiLoturi[i] << " ";
		}
		out << endl;
		return out;
	}
	//op >> pt fis text
	friend ifstream& operator>>(ifstream& in, Produs& p) {
		char buffer[100];
		in >> buffer;
		if (p.denumire != NULL) {
			delete[]p.denumire;
		}
		p.denumire = new char[strlen(buffer) + 1];
		strcpy(p.denumire, buffer);
		in >> p.categorie;
		in >> p.pret;
		if (p.cantitatiLoturi != NULL) {
			delete[]p.cantitatiLoturi;
		}
		in >> p.nrLoturi;
		for (int i = 0;i < p.nrLoturi;i++) {
			in >> p.cantitatiLoturi[i];
		}
		return in;
	}
	//op scriere in fisier binar 
	void scriereInFisarBinar(fstream& fis) {
		//luam o lungime pt vectorul de char
		int n = strlen(this->denumire);
		fis.write((char*)&n, sizeof(n));
		for (int i = 0;i < n;i++) {
			fis.write((char*)&this->denumire[i], sizeof(char));
		}
		//luam lungime pt string si o scriem
		int m = this->categorie.size();
		fis.write((char*)&m, sizeof(m));
		for (int i = 0;i < m;i++) {
			fis.write((char*)&this->categorie[i], sizeof(char));
		}
		fis.write((char*)&this->pret, sizeof(this->pret));
		fis.write((char*)&this->nrLoturi, sizeof(this->nrLoturi));
		for (int i = 0;i < this->nrLoturi;i++) {
			fis.write((char*)&this->cantitatiLoturi[i], sizeof(int));
		}
	}
	void citireDinFisierBinar(fstream& fis) {
		int n = 0;
		fis.read((char*)&n, sizeof(n));
		if (this->denumire != NULL) {
			delete[]this->denumire;
		}
		this->denumire = new char[n + 1];
		for (int i = 0;i < n;i++) {
			fis.read((char*)&this->denumire[i], sizeof(char));

		}
		this->denumire[n] = '\0';
		int m = 0;
		fis.read((char*)&m, sizeof(m));
		string aux(m, ' ');
		for (int i = 0;i < m;i++) {
			fis.read((char*)&aux[i], sizeof(char));
		}
		this->categorie = aux;
		fis.read((char*)&this->pret, sizeof(this->pret));
		fis.read((char*)&this->nrLoturi, sizeof(this->nrLoturi));
		if (this->cantitatiLoturi != NULL) {
			delete[]this->cantitatiLoturi;
		}
		this->cantitatiLoturi = new int[this->nrLoturi];
		for (int i = 0;i < this->nrLoturi;i++) {
			fis.read((char*)&this->cantitatiLoturi[i], sizeof(int));
		}
	}
};
int Produs::contor = 0;
class ProdusPerisabil :public Produs {
private:
	int zile;
public:
	ProdusPerisabil() :Produs() {
		this->zile = 0;
	}
	ProdusPerisabil(const char* denumire, string categorie, float pret, int nrLoturi, const int* cantitateLoturi, int zile) :Produs(denumire, categorie, pret, nrLoturi, cantitateLoturi) {
		this->zile = zile;
	}
	ProdusPerisabil(const ProdusPerisabil& pp) :Produs(pp) {
		this->zile = pp.zile;
	}
	~ProdusPerisabil() {

	}
	ProdusPerisabil& operator=(const ProdusPerisabil& pp) {
		if (this != &pp) {
			Produs::operator =(pp);
			this->zile = pp.zile;
		}
		return *this;
	}
	//op<<
	friend ostream& operator<<(ostream& out, const ProdusPerisabil& pp) {
		out << (const Produs&)pp << endl;
		out << "zile: " << pp.zile << endl;
		return out;
	}
	friend istream& operator>>(istream& in, ProdusPerisabil& pp) {
		in >> (Produs&)pp;
		in >> pp.zile;
		return in;
	}

};
class Comanda {
	string client;
	int nrProduse;
	Produs* produse;
public:
	Comanda() {
		this->client = "necunoscut";
		this->nrProduse = 0;
		this->produse = NULL;
	}
	Comanda(string client, int nrProduse, const Produs* produse) {
		this->client = client;
		this->nrProduse = nrProduse;
		if (nrProduse > 0 && produse != NULL) {
			
			this->produse = new Produs[nrProduse];
			for (int i = 0;i < nrProduse;i++) {
				this->produse[i] = produse[i];
			}
		}
		else {
			this->nrProduse = 0;
			this->produse = NULL;
		}
	}
	Comanda(const Comanda& c) {
		this->client = c.client;
		this->nrProduse = c.nrProduse;
		if (c.nrProduse > 0 && c.produse != NULL) {

			this->produse = new Produs[c.nrProduse];
			for (int i = 0;i < c.nrProduse;i++) {
				this->produse[i] = c.produse[i];
			}
		}
		else {
			this->nrProduse = 0;
			this->produse = NULL;
		}

	}
	~Comanda() {
		if (this->produse != NULL) {
			delete[]this->produse;
		}
	}
	Comanda& operator=(const Comanda& c) {
		if (this != &c) {
			if (this->produse != NULL) {
				delete[]this->produse;
			}
			this->client = c.client;
			this->nrProduse = c.nrProduse;
			if (c.nrProduse > 0 && c.produse != NULL) {

				this->produse = new Produs[c.nrProduse];
				for (int i = 0;i < c.nrProduse;i++) {
					this->produse[i] = c.produse[i];
				}
			}
			else {
				this->nrProduse = 0;
				this->produse = NULL;
			}
		}
		return*this;
	}

};
int main() {
	//constructori 
	Produs p1;
	int loturi[2] = { 10,25 };
	Produs p2("Cafea", "Bauturi", 35, 2, loturi);
	Produs p3(p2);
	//getter si sette rpt char*
	p2.setDenumire("suc");
	cout << p2.getDenumire();
	//scriere si citire fis text
	ofstream fout("fisier.txt", ios::out);
	if (fout.is_open()) {
		fout << p1;
		fout.close();
	}
	Produs pCitit;
	ifstream fin("fisier.txt", ios::in);
	if (fin.is_open()) {
		fin >> pCitit;
		fin.close();
	}
	cout << pCitit<<endl;
	//scriere si citire fis binar
	fstream foutBin("fisier.txt", ios::binary | ios::out);
	if (foutBin.is_open()) {
		p1.scriereInFisarBinar(foutBin);
		foutBin.close();
	}
	Produs pCititBin;
	fstream finBin("fisier.txt", ios::binary | ios::out);
	if (finBin.is_open()) {
		pCititBin.citireDinFisierBinar(finBin);
		finBin.close();
	}
	cout << pCititBin << endl;



}