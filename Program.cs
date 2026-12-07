using DeliveryApp;
using System.Runtime.CompilerServices;
using static System.Console;
using ClientList = System.Collections.Generic.List<DeliveryApp.BaseClient>;

void OrderZ(IMakeZakaz order, bool how = false)
{
    order.MakeZakaz(how);
}

ClientList clients = new ClientList();

var fc = new FClient("Vlad");
var uc = new UClient("GmbH Farben");
var gc = new GuestClient("Guest_4");

OrderZ(fc, false);
OrderZ(uc, false);

BaseClient bc = fc;
bc.ConnectEarly();
bc.ConnectLate();

Console.ReadLine();