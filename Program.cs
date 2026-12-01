using DeliveryApp;
using System.Runtime.CompilerServices;
using static System.Console;
using ClientList = System.Collections.Generic.List<DeliveryApp.BaseClient>;

ClientList clients = new ClientList();
clients.Add(new FClient("Vlad"));
clients.Add(new UClient("GmBH Farben"));

foreach (var client in clients)
{
    WriteLine(client.About());
    client.MakeZakaz(true);
}

FClient a = new FClient("Client1");
FClient b = (FClient)a.ShallowCopy();
FClient c = (FClient)a.DeepCopy();

a.MakeZakaz();
b.PrintZakaz(0);
c.PrintZakaz(0);

Kurier kur1 = new Kurier("Nadya");
Zakaz ztest = new Zakaz(10);

ztest.CheckAbility(kur1);

Zakaz zmatch = new Zakaz(10);

if(ztest.Equals(zmatch))
{
    WriteLine($"Two zakazes with id #{ztest.Id} - same");
}

Console.ReadLine();