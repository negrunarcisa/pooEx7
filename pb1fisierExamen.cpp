#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

using namespace std;

enum Categorie { ADMINISTRATIVA, SOCIALA, TEHNICA };

class Petitie {
private:
	const int cod;              // membru const
	string numeSolicitant;
	string dataDepunerii;
	Categorie categorie;
	char* descriere;            // membru alocat dinamic
	static int nrPetitii;

public:
	Petitie(int _cod) :cod(_cod) {
		this->numeSolicitant = "Anonim";
		this->dataDepunerii = "Necunoscuta";
		this->categorie = ADMINISTRATIVA;
		this->descriere = nullptr;
		this->nrPetitii++;
	}


	Petitie(int _cod, string _numeSolicitant, string _dataDepunerii, Categorie _categorie, const char* _descriere) :cod(_cod) {
		this->numeSolicitant = _numeSolicitant;
		this->dataDepunerii = _dataDepunerii;
		this->categorie = _categorie;
		this->descriere = new char[strlen(_descriere) + 1];
		strcpy(this->descriere, _descriere);
		this->nrPetitii++;

	}

	Petitie(const Petitie& p) :cod(p.cod) {
		this->numeSolicitant = p.numeSolicitant;
		this->dataDepunerii = p.dataDepunerii;
		this->categorie = p.categorie;

		this->descriere = new char[strlen(p.descriere) + 1];
		strcpy(this->descriere, p.descriere);
		
		this->nrPetitii++;
	}


	Petitie& operator=(const Petitie& p) {
		if (this != &p) {
			this->numeSolicitant = p.numeSolicitant;
			this->dataDepunerii = p.dataDepunerii;
			this->categorie = p.categorie;
			if (p.descriere != nullptr) {
				delete[] this->descriere;
				this->descriere = new char[strlen(p.descriere) + 1];
				strcpy(this->descriere, p.descriere);
			}
			
		}
		return *this;
	}


	~Petitie() {
		if (descriere != nullptr) {
			delete[] this->descriere;
			this->descriere = nullptr;
		}
	}


	friend ostream& operator<<(ostream& out, const Petitie& p);
};
	
int Petitie::nrPetitii = 0;


ostream& operator<<(ostream& out, const Petitie& p) {
	out << "\nCodul este: " << p.cod;
	out << "\nNumele solicitantului este: " << p.numeSolicitant;
	out << "\nData solicitarii este: " << p.dataDepunerii;
	out << "\nCategoria din care face parte solicitarea este: " << p.categorie;
	out << "\nDescrierea: " << p.descriere;
	//out << "\nNumarul petitiilor este: " << Petitie::nrPetitii << endl;

	return out;
}
int main()
{
	Petitie p1(1);
	cout << p1;

	//Petitie p2(2, "Ion Gheorghe", "01.02.2025", ADMINISTRATIVA, "Deschisa");
	//cout << p2;

	return 0;
}