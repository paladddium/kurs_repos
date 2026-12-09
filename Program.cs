using DeliveryApp;
using System.Runtime.CompilerServices;
using static System.Console;
using ClientList = System.Collections.Generic.List<DeliveryApp.BaseClient>;

WriteLine("Demo C#");

Zakaz z1 = new Zakaz(0);
Zakaz z2 = new Zakaz(0);
z1.FormZakaz(true);
z2.FormZakaz(false, 10);

Cost c1 = new Cost(1005);
Cost c2 = new Cost(1500);

WriteLine($"Cost1 {c1.Kopecks} and Cost2 {c2.Kopecks} same? : {c1 == c2}");

c1 += c2;
WriteLine($"Cost1 became {c1.Kopecks} after increment to Cost2");

BaseClient cl1 = new FClient("Vlad");
BaseClient cl2 = new UClient("GmbH Random");

WriteLine(cl1);
WriteLine(cl2);

WriteLine($"Cost 10*5 is {Calculator.CalcCost(10, 5)}");
WriteLine($"Cost 1.25*4.0 is {Calculator.CalcCost(1.25, 4.0)}");
// Calculator.CalcCost("100", 2); ошибка

WriteLine($"Form ToString for Cost1: {c1}");

Manager<FClient> FManager = new();
FManager.Add(new FClient("Kolya"));
WriteLine(FManager[0]);

Manager<UClient> UManager = new();
UManager.Add(new UClient("GmbH Farben"));

Manager<IMakeZakaz> UniversalManager = new();
UniversalManager.TakeAll(FManager);
UniversalManager.TakeAll(UManager);
WriteLine($"Total in UniversalManager: {UniversalManager.Count}");

Console.ReadLine();