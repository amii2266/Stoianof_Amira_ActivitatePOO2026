#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;
enum Tip {
	single, suita, deluxe,
};

class Camera {
private:
	int nrCamera;
	int etaj;
	int nrFacilitati;
	float* preturiFacilitati;
	char* denumire;
	Tip tipCamera;
	float pret;
	const int id;
	static int contor;
public:
//constr fara param
	Camera() :id(contor++) {
		this->nrCamera = 0;
		this->etaj = 0;
		this->pret=0;
		this->nrFacilitati = 0;
		this->preturiFacilitati = NULL;
		this->denumire = new char[strlen("Standard") + 1];
		strcpy(this->denumire, "Standard");
		this->tipCamera = single;

	}
	//constr cu par
	Camera(int nrCamera, int etaj,float pret,int nrFacilitati, float*preturiFacilitati, const char* denumire, Tip tipCamera) :id(contor++) {
		this->nrCamera = nrCamera;
		this-> etaj = etaj;
		this->nrFacilitati = nrFacilitati;
		this->preturiFacilitati = new float[nrFacilitati];
		for (int i = 0;i < nrFacilitati;i++) {
			this->preturiFacilitati[i] = preturiFacilitati[i];
		}
		this->pret = pret;
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->tipCamera = tipCamera;

	}
	//constr de copiere
	Camera(const Camera& c) :id(contor++) {
		this->nrCamera = c.nrCamera;
		this->etaj = c.etaj;
		this->pret = c.pret;
		this->nrFacilitati = c.nrFacilitati;
		this->preturiFacilitati = new float[c.nrFacilitati];
		for (int i = 0;i < c.nrFacilitati;i++) {
			this->preturiFacilitati[i] = c.preturiFacilitati[i];
		}
		this->denumire = new char[strlen(c.denumire) + 1];
		strcpy(this->denumire, c.denumire);
		this->tipCamera = c.tipCamera;
	}

	
	//destructor
	~Camera() {
		if (this->denumire != NULL) {
			delete[]this->denumire;
		}
		if (this->preturiFacilitati != NULL) {
			delete[]this->preturiFacilitati;
		}
	}
	friend ostream& operator<<(ostream& out, const Camera& c) {
		out << "ID camera: " << c.id << endl;
		out << "Denumire: " << c.denumire << endl;
		out << "pret: " << c.pret << endl;
		out << "etaj: " << c.etaj << endl;
		out << "Tip: " << c.tipCamera <<" " << endl;
		out << "nr facilitati: " << c.nrFacilitati << endl;
		for (int i = 0;i < c.nrFacilitati;i++) {
			out << c.preturiFacilitati[i]<<" ";
		}
		return out;
	}
	//get si set pt denumire
	const char* getDenumire() {
		return this->denumire;
	}
	void setDenumire(const char* denumire) {
		if (denumire != NULL && strlen(denumire) >= 3) {
			if (this->denumire != NULL) {
				delete[]this->denumire;
			}
			this->denumire = new char[strlen(denumire) + 1];
			strcpy(this->denumire, denumire);
		}
		else {
			throw exception("Denumire incorecta");
		}
	}
	//++ prefixat
	Camera& operator++() {
		this->etaj++;
		return *this;
	}
	//++ postfixat
	Camera operator++(int) {
		Camera copie = *this;
		this->etaj++;
		return copie;
	}
	


	//op + ob+val
	Camera operator+(float val) {
		Camera copie = *this;
		copie.pret += val;
		return copie;
	}
	//op +, ob+ob
	Camera operator+(const Camera& c) {
		Camera copie = *this;
		copie.pret = this->pret + c.pret;
		return copie;
	}
	//nr+ob
	friend Camera operator+(float val, const Camera& c) {
		Camera copie = c;
		copie.pret += val;
		return copie;
	}
	//pt string
	
	bool operator <=(const Camera& camera) {
		float suma1 = 0;//adun din this
		float suma2 = 0;//adun din c
		for (int i = 0;i < this->nrFacilitati;i++) {
			suma1 += this->preturiFacilitati[i];
		}
		for (int i = 0;i < camera.nrFacilitati;i++) {
			suma2 += camera.preturiFacilitati[i];
		}
		if (suma1 <= suma2) {
			return true;
		}
		else { return false; }

	}
	//getter de pret
	float getPret() {
		return this->pret;
	}

	//metoda care arata daca facilitatile depasesc un anumit prag 
	bool depasestePrag(float prag) {
		float suma = 0;
		for (int i = 0;i < this->nrFacilitati;i++) {
			suma += this->preturiFacilitati[i];
		}
		return suma > prag;

	}
	Camera& operator!() {
		if (this->preturiFacilitati != NULL) {
			delete[]this->preturiFacilitati;
		}
		this->preturiFacilitati = NULL;
		this->nrFacilitati = 0;
		return *this;
	}
};
float calculeazaPretTotal(Camera* camere, int nrCamere) {
	float s = 0;
	for (int i = 0;i < nrCamere;i++) {
		s += camere[i].getPret();
	}
	return s;
}
int Camera::contor = 0;
int main() {
	Camera c1;
	cout << c1 << endl;
	float f[] = { 50,20,60 };
	Camera c2(200, 2,300,3,f, "Continental", single);
	Camera c3 = c2;
	cout << c2 << endl;
	cout << c3 << endl;

	

	try {
		c2.setDenumire("Sd");
	}
	catch (exception& e) {
		cout << e.what() << endl;
	}
	cout << "denumire modificata: " << c2.getDenumire()<<endl;
	cout << c3 << endl;
	Camera c4 = ++c3;
	cout << c4 << endl;
	Camera c5 = c3++;
	cout << c5 << endl;
	cout<<calculeazaPretTotal(new Camera[3]{ c1,c2,c3 }, 3);
	cout << endl;
	Camera c = c2 + 50;
	cout << c << endl;
	Camera c6 = c2 + c3;
	cout << c6 << endl;
	Camera c7 = 50 + c2;
	cout << c7 << endl;
	cout << c.depasestePrag(100) << endl;
	if (c2 <= c7) {
		cout << "c2 cheltuie mai putin "<<endl;
	}
	else {
		cout << "c2 are facilitatile mai scumpe" << endl;
	}
	!c6;
	cout << c6 << endl;
}