#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include<cstring>
#include<fstream>
using namespace std;
class PachetVacanta {
	char* destinatie;
	string transport;
	float pret;
	int nrExcursii;
	float* preturiExcursii;
	const int id;
	static int contor;
public:
	PachetVacanta() :id(contor++) {
		this->destinatie = new char[strlen("necunoscut") + 1];
		strcpy(this->destinatie, "necunoscut");
		this->transport = "avion";
		this->pret = 0;
		this->nrExcursii = 0;
		this->preturiExcursii = NULL;
	}
	PachetVacanta(const char* destinatie, string transport, float pret, int nrExcursii, const float* preturiExcusrsii) :id(contor++)
	{
		this->destinatie = new char[strlen(destinatie) + 1];
		strcpy(this->destinatie, destinatie);
		this->transport = transport;
		this->pret = pret;
		this->nrExcursii = nrExcursii;
		this->preturiExcursii = new float[nrExcursii];
		for (int i = 0;i < nrExcursii;i++) {
			this->preturiExcursii[i] = preturiExcursii[i];
		}
	}
	PachetVacanta(const PachetVacanta& p) :id(contor++) {
		this->destinatie = new char[strlen(p.destinatie) + 1];
		strcpy(this->destinatie, p.destinatie);
		this->transport = p.transport;
		this->pret = p.pret;
		this->nrExcursii = p.nrExcursii;
		this->preturiExcursii = new float[p.nrExcursii];
		for (int i = 0;i < p.nrExcursii;i++) {
			this->preturiExcursii[i] = p.preturiExcursii[i];
		}
		
	}
~PachetVacanta() {
			if (this->destinatie != NULL) {
				delete[]this->destinatie;
			}
			if (this->preturiExcursii != NULL) {
				delete[]this->preturiExcursii;
			}

	}
//op =
PachetVacanta&operator=(const PachetVacanta& p) {
	if (this != &p) {
		if (this->destinatie != NULL) {
			delete[]this->destinatie;
		}
		if (this->preturiExcursii != NULL) {
			delete[]this->preturiExcursii;
		}
		this->destinatie = new char[strlen(p.destinatie) + 1];
		strcpy(this->destinatie, p.destinatie);
		this->transport = p.transport;
		this->pret = p.pret;
		this->nrExcursii = p.nrExcursii;
		this->preturiExcursii = new float[p.nrExcursii];
		for (int i = 0;i < p.nrExcursii;i++) {
			this->preturiExcursii[i] = p.preturiExcursii[i];
		}
	}
	return *this;
}
//getter pt pret
int getPretBaza() {
	return this->pret;
}
//getter pt nr exc
int getNrExcursii() {
	return this->nrExcursii;
}
//op +, ob plus ob
PachetVacanta operator+(const PachetVacanta& p) {
	PachetVacanta copie = *this;
	copie.pret = this->pret + p.pret;
	return copie;
}
//op + o+nr
PachetVacanta operator+(float val) {
	PachetVacanta copie = *this;
	copie.pret = this->pret + val;
	return copie;
}
//nr+ob, n are this
friend PachetVacanta operator+(float val, const PachetVacanta& p) {
	PachetVacanta copie = p;
	copie.pret = p.pret + val;
	return copie;

}
//op +=, n are copie se face cu this
PachetVacanta& operator+=(float val) {
	this->pret += val;
	return *this;
}
// op ++ prefixat
PachetVacanta& operator++(){
	this->nrExcursii++;
	return *this;
}
//op ++ postincr
PachetVacanta operator++(int val){
	PachetVacanta copie = *this;
	this->nrExcursii++;
	return copie;

}
//op -= care scade 2 obiecte
PachetVacanta& operator-=(const PachetVacanta& p) {
	if (this->pret > p.pret) {
		this->pret -= p.pret;
	}
	else {
		this->pret = 0;
	}
	return *this;
}

// op == care compara daca 2 destinatii sunt la fel si daca preturile sunt la fel
bool operator==(const PachetVacanta& p) {
	if (strcmp(this->destinatie, p.destinatie) != 0)
		return false;
	if (this->pret != p.pret)
		return false;
	return true;
}
//op [] are tipul vectorului
float& operator[](int index) {
	if (index >= 0 && index <= this->nrExcursii) {
		return this->preturiExcursii[index];
	}

}
//op de cast la float care calculeaza suma preturilor excursiilor
explicit operator float() {
	float s = 0;
	for (int i = 0;i < this->nrExcursii;i++) {
		s += this->preturiExcursii[i];
	}
	return s;
}
//op de cast la int care da nr de excursii#
explicit operator int() {
	return this->nrExcursii;
}
//op functie care aplica un discount la pret
float operator()(int discount) {
	return (this->pret - (discount / 100.0) * this->pret);
}
// op << in consula
friend ostream& operator<<(ostream& out, const PachetVacanta& p) {
	out << "destinatie: " << p.destinatie << endl;
	out << "transport: " << p.transport << endl;
	out << "pret: " << p.pret << endl;
	out << "nr excursii: " << p.nrExcursii << endl;
	for (int i = 0;i < p.nrExcursii;i++) {
		out << p.preturiExcursii[i] << " ";
	}
	return out;
}
friend istream& operator>>(istream& in,  PachetVacanta& p) {
	//p1: buffer
	char buffer[100];
	in >> buffer;
	//p2: dezalocam char*
	if (p.destinatie != NULL) {
		delete[]p.destinatie;
	}
	p.destinatie = new char[strlen(buffer) + 1];
	strcpy(p.destinatie, buffer);
	in >> p.transport;
	in >> p.pret;
	in >> p.nrExcursii;
	//dezalocam vectorul de preturi
	if (p.preturiExcursii != NULL) {
		delete[]p.preturiExcursii;
	}
	//alocam vectorul
	p.preturiExcursii = new float[p.nrExcursii];
	for (int i = 0;i < p.nrExcursii;i++) {
		in >> p.preturiExcursii[i];
	}
	return in;
}
friend ofstream& operator<<(ofstream& out, const PachetVacanta& p) {
	
	out << p.destinatie << endl;
	out << p.transport << endl;
	out << p.pret << endl;
	out << p.nrExcursii << endl;
	for (int i = 0; i < p.nrExcursii - 1; i++)
		out << p.preturiExcursii[i] << " ";
	if (p.nrExcursii > 0)
		out << p.preturiExcursii[p.nrExcursii - 1];
	out << endl;
	return out;
 }
//op >> pt fisiere text
friend ifstream& operator>>(ifstream& ifs,  PachetVacanta& p) {
	char buffer[100];
	ifs >> buffer;
	if (p.destinatie != NULL) {
		delete[]p.destinatie;
	}
	p.destinatie = new char[strlen(buffer) + 1];
	strcpy(p.destinatie, buffer);
	ifs >> p.transport;
	ifs >> p.pret;
	ifs>> p.nrExcursii;
	if (p.preturiExcursii != NULL) {
		delete[]p.preturiExcursii;
	}
	p.preturiExcursii = new float[p.nrExcursii];
	for (int i = 0;i < p.nrExcursii;i++) {
		ifs >> p.preturiExcursii[i];
	}
	return ifs;
}
void scriereInFisierBinar(fstream& fis) {
	fis.write((char*)&this->pret, sizeof(this->pret));
	fis.write((char*)&this->nrExcursii, sizeof(this->nrExcursii));
	int n = strlen(this->destinatie);
	fis.write((char*)&n, sizeof(n));
	for (int i = 0;i < n;i++) {
		fis.write((char*)&this->destinatie, sizeof(char));
	}
	for (int i = 0;i < this->nrExcursii;i++) {
		fis.write((char*)&this->preturiExcursii[i], sizeof(float));
	}
}
void citireDinFisierBinar(fstream& fis) {
	fis.read((char*)&this->pret, sizeof(this->pret));
	fis.read((char*)this->nrExcursii, sizeof(this->nrExcursii));
	int n = 0;
	fis.read((char*)&n, sizeof(n));
	if (this->destinatie != NULL) {
		delete[]this->destinatie;
	}
	this->destinatie = new char[n + 1];
	for (int i = 0;i < n;i++) {
		fis.read((char*)&this->destinatie[i], sizeof(char));
	}
	this->destinatie[n] = '\0';
	if (this->preturiExcursii != NULL) {
		delete[]this->preturiExcursii;
	}
	this->preturiExcursii = new float[this->nrExcursii];
	for (int i = 0;i < this->nrExcursii;i++) {
		fis.read((char*)&this->preturiExcursii[i], sizeof(float));
	}
}
};
int PachetVacanta::contor = 0;
//RELATIA IS A-MOSTENIRE
class PachetAllInclusive:public PachetVacanta {
private:
	int nrBauturi;

public:
	PachetAllInclusive() :PachetVacanta() {
		this->nrBauturi = 0;
	}
	PachetAllInclusive(const char* destinatie, float pret,string transport, int nrExcursii, const float* pretExcursii, int nrBauturi) :PachetVacanta(destinatie,transport, pret,nrExcursii, pretExcursii) {
		this->nrBauturi = nrBauturi;
	}
	PachetAllInclusive(const PachetAllInclusive& pai) :PachetVacanta(pai) {
		this->nrBauturi = pai.nrBauturi;
	}
	~PachetAllInclusive() {

	}
	//afisare la consola
	friend ostream& operator<<(ostream& out, const PachetAllInclusive& pai) {
		out << (PachetVacanta)pai;
		out << "Bauturi incluse: " << pai.nrBauturi;
		return out;
	}
	friend istream& operator>>(istream& in,  PachetAllInclusive& pai) {
		in >> (PachetVacanta&)pai;
		in >> pai.nrBauturi;
		return in;
	}
	//set nrbauturi
	void setBauturi(int nrBauturi) {
		if (nrBauturi > 0)
			this->nrBauturi = nrBauturi;
		else this->nrBauturi = 0;
	}
	//getter bauturi
	int getNrBauturi() {
		return this->nrBauturi;
	}
};
//RELATIA HAS A O AGENTIE ARE UN PACHET VACANTA
class Agentie {
	string nume;
	PachetVacanta pachet;
public:
	Agentie() {
		this->nume = "agentie";
	}
	Agentie(string nume, PachetVacanta pachet) {
		this->nume = nume;
		this->pachet = pachet;

	}
	friend ostream& operator<<(ostream& out, const Agentie& ag) {
		out << ag.nume<<endl;
		out << ag.pachet << endl;
	}
};
int main() {
	//fisier text
	float exc[2] = { 100.0f,200.0f };
	PachetVacanta p1("Italia", "Avion", 300.0f, 2, exc);
	PachetVacanta p2(p1);
	ofstream fout("fisier.txt", ios::out);
	fout << p1;
	fout.close();
	PachetVacanta pCitit;
	ifstream fin("fisier.txt", ios::in);
	if (!fin.is_open()) {
		cout << "Nu s-a deschis fisier.txt!" << endl;
	}
	else {
		fin >> pCitit;
		fin.close();
		cout << pCitit << endl;
	}
	//scriere in fisier bina
	fstream fbin("fisier.txt", ios::binary | ios::out);
	if (fbin.is_open()) {
		p1.scriereInFisierBinar(fbin);
		fbin.close();
	}
	//scriere in fisier binar
	PachetVacanta pCititBin;
	fstream finBin("fisier.txt", ios::binary | ios::in);
	if (!finBin.is_open()) {
		cout << "nu s a deschis " << endl;
	}
	else {
		finBin >> pCititBin;
		finBin.close();
		cout << pCititBin;
	}
	//op de cast
	int nrExc=(int)p1;
	cout << nrExc << endl;
	cout << p1(15) << endl;
	//
}