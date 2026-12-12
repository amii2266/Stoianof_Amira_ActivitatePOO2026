#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;
class ComandaService {
private:
	static int nrComenzi;
	const int id;
	char* numeClient;
	float manopera;
	float* preturiPiese;
	int nrPiese;
public:
	//1. constr fara parametri
	ComandaService() :id(nrComenzi++) {
		this->numeClient = new char[strlen("Anonim") + 1];
		strcpy(this->numeClient, "Anonim");
		this->manopera = 0;
		this->preturiPiese = NULL;
		this->nrPiese = 0;
	}
	//constr cu parametrii cu validari
	ComandaService(const char* numeClient, float manopera, float* preturiPiese, int nrPiese) :id(nrComenzi++) {
		if (numeClient != NULL) {
			this->numeClient = new char[strlen(numeClient) + 1];
			strcpy(this->numeClient, numeClient);
		}
		else{
			this->numeClient = new char[strlen("Anonim") + 1];
			strcpy(this->numeClient, "Anonim");
		}
		if (manopera >= 0) {
          this->manopera = manopera;
		}
		else {
			this->manopera = 0;
		}
		if (nrPiese >= 0 && preturiPiese != NULL) {
			this->nrPiese = nrPiese;
			this->preturiPiese = new float[nrPiese];
			for (int i = 0;i < nrPiese;i++) {
				this->preturiPiese[i] = preturiPiese[i];
			}
		}
		else{
			this->preturiPiese = NULL;
			this->nrPiese = 0;
		}
	}
	//constr de copiere
	ComandaService(const ComandaService& c):id(nrComenzi++) {
		this->numeClient = new char[strlen(c.numeClient) + 1];
		strcpy(this->numeClient, c.numeClient);
		this->manopera = c.manopera;
		if (c.nrPiese >= 0 && c.preturiPiese != NULL) {
			this->nrPiese = c.nrPiese;
			this->preturiPiese = new float[c.nrPiese];
			for (int i = 0;i < c.nrPiese;i++) {
				this->preturiPiese[i] = c.preturiPiese[i];
			}
		}
		else {
			this->preturiPiese = NULL;
			this->nrPiese = 0;
		}
	}
	//destructor
	~ComandaService() {
		if (this->numeClient != NULL) {
			delete[] this->numeClient;

		}
		if (this->preturiPiese != NULL) {
			delete[]this->preturiPiese;
		}
	}
	//operator =
	ComandaService& operator=(const ComandaService& c) {
		if (this != &c) {
			if (this->numeClient != NULL) {
				delete[] this->numeClient;

			}
			if (this->preturiPiese != NULL) {
				delete[]this->preturiPiese;
			}
			this->numeClient = new char[strlen(c.numeClient) + 1];
			strcpy(this->numeClient, c.numeClient);
			this->manopera = c.manopera;
			if (c.nrPiese >= 0 && c.preturiPiese != NULL) {
				this->nrPiese = c.nrPiese;
				this->preturiPiese = new float[c.nrPiese];
				for (int i = 0;i < c.nrPiese;i++) {
					this->preturiPiese[i] = c.preturiPiese[i];
				}
			}
			else {
				this->preturiPiese = NULL;
				this->nrPiese = 0;
			}
		}
		return *this;
	}
	//operator <<
	friend ostream& operator<<(ostream& out, const ComandaService& c) {
		out << "Id comanda: " << c.id << endl;
		out << "Nume client: " << c.numeClient << endl;
		out << "Manopera: " << c.manopera << endl;
		out << "Numar piese: " << c.nrPiese << endl;
		for (int i = 0;i < c.nrPiese;i++) {
			out << c.preturiPiese[i]<<" ";
		}
		out << endl;
		return out;
	}
	//operator []
	float operator [](int index) {
		static int eroare = -1;
		if (index >= 0 && index < this->nrPiese) {
			return this->preturiPiese[index];
		}
		else
			return eroare;
	}
	//op de cast la float
	explicit operator float(){
		float total = 0;
		for (int i = 0;i < this->nrPiese;i++) {
			total = manopera + this->preturiPiese[i];
		}
	}
	//op += pt vector 
	ComandaService& operator+=(float pret) {
		float* aux = new float[this->nrPiese + 1];
		for (int i = 0;i < this->nrPiese;i++) {
			aux[i] = this->preturiPiese[i];
		}
		aux[this->nrPiese] = pret;
		if (this->preturiPiese != NULL) {
			delete[]this->preturiPiese;
		}
		this->preturiPiese = aux;
		this->nrPiese++;
		return *this;
	}
	//op + pt ob+float
	ComandaService operator+(float val) {
		ComandaService temp = *this;
		temp.manopera += val;
		return temp;
	}
	//op + pt float+ob
	friend ComandaService operator+(float val, const ComandaService& c) {
		ComandaService temp = c;
		temp.manopera += val;
		return temp;
	}
	//op == nume,manopera,nr piese
	bool operator==(const ComandaService& c) {
		if (strcmp(this->numeClient, c.numeClient) != 0) {
			return false;
		}
		if (this->manopera != c.manopera) {
			return false;
		}
		if (this->nrPiese != c.nrPiese) {
			return false;
		}
		return true;
	}
	//getter si setter pt manopera
	float getManopera() {
		return this->manopera;
	}
	void setManopera(float manopera) {
		if (manopera > 0) {
			this->manopera = manopera;
		}
	}
	//getter si setter pt nume
	const char* getNumeClient() {
		char* copie = new char[strlen(this->numeClient) + 1];
		strcpy(copie, this->numeClient);
		return copie;
	}
	void setNume(const char* numeClient) {
		if (this->numeClient != NULL) {
			delete[] this->numeClient;
		}
		this->numeClient = new char[strlen(numeClient) + 1];
		strcpy(this->numeClient, numeClient);
	}
	//setter pe tot vectorul
	void setPreturiPiese(int nrPiese, float* preturiPiese) {
		if (this->preturiPiese != NULL) {
			delete[]this->preturiPiese;
		}
		this->nrPiese = nrPiese;
		this->preturiPiese = new float[nrPiese];
		for (int i = 0;i <nrPiese;i++) {
			this->preturiPiese[i] = preturiPiese[i];
		}
	}
};
int ComandaService::nrComenzi = 0;
int main() {
	//constr fara par
	ComandaService c1;
	cout << c1 << endl;
	//constr cu parametri
	float preturi[] = { 22.4,21,2 };
	ComandaService c2("Andrei", 2000, preturi, 3);
	cout << "constr cu par: " << endl << c2 << endl;
	//constr de copiere
	ComandaService c4(c2);
	cout << "constr de copiere: " << endl << c4 << endl;
	//op []
	cout << c2[1] << endl;
	//op =
	c1 = c2;
	cout << "dupa op = " << endl << c1 << endl;
	//op de cast la float
	float total = (float)c2;
	cout << "totalul: " << endl << total<<endl;
	//op +=
	c2 += 2;
	cout << "dupa +=: " << endl << c2;
  