using DeliveryApp;
using System.Runtime.CompilerServices;
using static System.Console;
using ClientList = System.Collections.Generic.List<DeliveryApp.BaseClient>;

void OrderZ(IMakeZakaz order, bool how = false)
{
    order.MakeZakaz(how);
}

void OrderZCheck(BaseClient client, bool how = false)
{
    if(client is IMakeZakaz order)
    {
        order.MakeZakaz(how);
    }
    else
    {
        Console.WriteLine("This client type cant order!");
    }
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

OrderZCheck(fc, false);
OrderZCheck(gc, false);

var kur1 = new Kurier("Petya", new AbilityBicycle());
var kur2 = new Kurier("Kolya", new AbilityCar());

Zakaz z = new Zakaz(10);

z.CheckAbility(kur1);
z.CheckAbility(kur2);

Kurier[] kuriers = { kur1, kur2 };
Array.Sort(kuriers);
Console.WriteLine("Kuriers sort:");
Console.WriteLine(kuriers[0]._name);
Console.WriteLine(kuriers[1]._name);

try
{
    OrderZ(uc, false);
    OrderZ(uc, false);
}
catch (NoNewOrdersAvailableException e)
{
    Console.WriteLine($"{e.Message} - order denied by system");
}
catch (Exception e)
{
    Console.WriteLine($"Error: {e.Message}");
}
finally
{
    Console.WriteLine("Order process finished");
}

Console.ReadLine();