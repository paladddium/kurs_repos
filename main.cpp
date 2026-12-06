#include "client.hpp"
#include "zakaz.hpp"
#include "kurier.hpp"
#include <memory>
#include "error.hpp"
#include <iostream>
using namespace std;

void OrderZ(IMakeZakaz& item, bool how = false)
{
	item.MakeZakaz(how);
}

void OrderZ_ByCast(BaseClient& item, bool how = false)
{
	if (auto* order = dynamic_cast<IMakeZakaz*>(&item))
	{
		order->MakeZakaz(how);
	}
	else
	{
		cout << item.GetName() << " cant order because doesnt follow current interface!\n";
	}
}

int main()
{
	cout << "Demonstration Software\n";
	{
		unique_ptr<FClient> fc = make_unique<FClient>("Vlados");
		unique_ptr<UClient> uc = make_unique<UClient>("GmbH Farben");
		unique_ptr<GuestClient> gc = make_unique<GuestClient>("Guest_4");

		OrderZ(*fc, true);
		OrderZ(*uc, false);

		unique_ptr<BaseClient> fc_test = make_unique<FClient>("Petya");
		fc_test->Connection1();
		fc_test->Connection2();

		unique_ptr<BaseClient> gc_test = make_unique<GuestClient>("Guest_5");

		OrderZ_ByCast(*fc_test, false);
		OrderZ_ByCast(*gc_test, false);

		Kurier kur1("Kolya", make_unique<AbilityBicycle>());
		Kurier kur2("Kirill", make_unique<AbilityCar>());

		Zakaz z1(10);

		kur1.CheckAbility(z1);
		kur2.CheckAbility(z1);

		try
		{
			OrderZ(*fc, true);
			OrderZ(*fc, true);
		}
		catch (const NoNewOrdersAvailable& error)
		{
			std::cout << error.what() << " — order denied by system\n";
		}
		catch (const std::exception& error)
		{
			std::cout << "Error: " << error.what() << "\n";
		}
	}
	cin.get();
}