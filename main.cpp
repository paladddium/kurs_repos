#include "client.hpp"
#include "zakaz.hpp"
#include "kurier.hpp"
#include <memory>

#include <iostream>
using namespace std;

void OrderZ(IMakeZakaz& item, bool how = false)
{
	item.MakeZakaz(how);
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
	}
	cin.get();
}