#include "client.hpp"
#include "zakaz.hpp"
#include "kurier.hpp"
#include <memory>

#include <iostream>
using namespace std;

int main()
{
	cout << "Demonstration Software\n";
	{
		unique_ptr<BaseClient> clients[3];
		clients[0] = make_unique<FClient>("Vlados");
		clients[1] = make_unique<FClient>("Vladislav");
		clients[2] = make_unique<UClient>("GmBH Farben");

		clients[0]->About();
		clients[2]->About();

		auto Fcloned = clients[0]->Clone();

		shared_ptr<Zakaz> z1 = clients[0]->MakeZakaz(true);
		shared_ptr<Zakaz> z2 = clients[2]->MakeZakaz(true);

		cout << z1->getID() << " is special? " << z1->IsSpecial() << "\n";
		cout << z2->getID() << " is special? " << z2->IsSpecial() << "\n";

		FClient def;

		FClient Forig("Kolya");
		auto z3 = Forig.MakeZakaz();
		FClient Fcopy = Forig;
		z3->FormZakaz();
		Fcopy.ZList();

		Zakaz::GloballIDIncrement();

		UClient Uorig("KB");
		auto z4 = Uorig.MakeZakaz();
		UClient Ucopy = Uorig;
		z4->FormZakaz();
		Ucopy.ZList();

		Kurier kur1("Nadya");
		z4->CheckAbility(kur1);

		Uorig = Uorig;

		FClient fmove = move(def);
		fmove = move(Forig);

		string tName = { fmove.GetName() };
		cout << "First letter in client`s name was: " << tName.substr(0, 1) << "\n";
		if (tName == "Kolya")
		{
			string t2 = tName + "\n";
			cout << "Yes, client is " << t2;
		}
		if (tName.find("Kol") != string::npos)
		{
			cout << "Yes, his name has 'Kol' part\n";
		}
	}
	cin.get();
}