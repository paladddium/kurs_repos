#include "client.hpp"
#include "zakaz.hpp"
#include "kurier.hpp"
#include <memory>
#include "error.hpp"
#include <iostream>
#include "rubles.hpp"
#include "calc.hpp"
#include "manager.hpp"
using namespace std;

int main()
{
	cout << "Demonstration Software\n";
	{
		cout << std::boolalpha;

		Zakaz z1(0);
		Zakaz z2(0);

		cout << "Zakaz 1 this time is same as Zakaz 2? : " << (z1 == z2) << "\n";

		z1.FormZakaz(true);
		z2.FormZakaz(false, 10);

		Cost c1(10, 5);
		Cost c2(10, 4);
		Cost c3(10, 5);

		cout << "Cost 1 this time is same as Cost 3? : " << (c1 == c3) << "\n";
		cout << "Cost 2 smaller than Cost 3? : " << (c2 < c3) << "\n";

		c3 = c1 + c3;
		cout << c3;

		c3 += c3;
		cout << c3;

		unique_ptr<BaseClient> cl1 = make_unique<FClient>("Vlad");
		unique_ptr<BaseClient> cl2 = make_unique<UClient>("GmbH Random");

		cout << *cl1;
		cout << *cl2;

		cout << "CalcCost (int) : " << CalcCost(10, 5) << "\n";
		cout << "CalcCost (double) : " << CalcCost(1.25, 4) << "\n";
		// cout << CalcCost(string("100"), 2) << "\n"; // ошибка компиляции (концепт Numeric)

		Manager<FClient> FManager("FClients");
		FManager.Add(make_unique<FClient>("Kolya"));
		FManager.MassMakeZakaz(false);
		cout << FManager[0];

		Manager<UClient> UManager("UClients");
		UManager.Add(make_unique<UClient>("Farben GmbH"));

		Manager<IMakeZakaz> UniversalManager("All Active Clients");
		UniversalManager.TakeAll(FManager);
		UniversalManager.TakeAll(UManager);
		cout << "Total in UniversalManager: " << UniversalManager.Size() << "\n";
	}
	cin.get();
}