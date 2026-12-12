using DeliveryApp;
using static System.Console;

// Обобщённый локальный метод (аналог обобщённой лямбды C++20)
static void PrintCollection<T>(string title, IEnumerable<T> items)
{
    WriteLine($"{title}: {string.Join(" | ", items)}");
}

WriteLine("=== LAB 07 (C#): COLLECTIONS, LINQ & LAMBDAS ===\n");

// ---------------------------------------------------------
// 1. КОЛЛЕКЦИИ (массив, List, LinkedList, Dictionary, Span)
// ---------------------------------------------------------
WriteLine("--- 1. Collections ---");

// Массив + ReadOnlySpan<Cost>
PrintCollection("Base tariffs (Cost[])", Cost.BaseTariffs);
WriteLine($"Sum of all tariffs (Span): {Cost.CalcTotalCost(Cost.BaseTariffs)}");
WriteLine($"Sum of first 2 tariffs (Span slice): {Cost.CalcTotalCost(Cost.BaseTariffs.AsSpan(0, 2))}\n");

// Полиморфный List<BaseClient>
List<BaseClient> clients = new()
{
    new FClient("Vlad"),
    new UClient("GmbH Random"),
    new GuestClient("Anonymous"),
    new FClient("Anna")
};

WriteLine("\nPolymorphic clients in List<BaseClient>:");
foreach (var cl in clients)
{
    Write($"  {cl.Name} -> {cl}");
}

// Manager из ЛР 6
Manager<FClient> FManager = new();
FManager.Add(new FClient("Kolya"));
Manager<UClient> UManager = new();
UManager.Add(new UClient("GmbH Farben"));

Manager<IMakeZakaz> UniversalManager = new();
UniversalManager.TakeAll(FManager);
UniversalManager.TakeAll(UManager);
WriteLine($"Total in UniversalManager: {UniversalManager.Count}\n");

// LinkedList<Zakaz> (аналог std::list)
var z1 = new Zakaz(0); z1.FormZakaz(false, 5);
var z2 = new Zakaz(0); z2.FormZakaz(true, 25);
var z3 = new Zakaz(0); z3.FormZakaz(false, 2);
var z4 = new Zakaz(0); z4.FormZakaz(true, 15);

LinkedList<Zakaz> dispatchQueue = new();
dispatchQueue.AddLast(z1);
dispatchQueue.AddLast(z2);
dispatchQueue.AddLast(z3);
dispatchQueue.AddLast(z4);

// Dictionary<string, Cost> (аналог std::map)
Dictionary<string, Cost> clientDebts = new()
{
    ["Vlad"] = new Cost(30000),
    ["GmbH Random"] = new Cost(120050)
};
clientDebts["Anna"] = new Cost(60000);

WriteLine("\nClient debts (Dictionary):");
foreach (var (name, debt) in clientDebts)
{
    WriteLine($"  {name}: {debt}");
}

// ---------------------------------------------------------
// 2 & 4. АЛГОРИТМЫ, LINQ И ЛЯМБДЫ
// ---------------------------------------------------------
WriteLine("\n--- 2 & 4. Algorithms, LINQ & Lambdas ---");

List<Zakaz> orders = new(dispatchQueue);

// Sort (сортировка на месте по весу)
orders.Sort((a, b) => a.Weight.CompareTo(b.Weight));
WriteLine("Sorted orders by weight:");
foreach (var z in orders) WriteLine($"  {z}");

// MinBy / MaxBy (аналог min_element / max_element)
var lightest = orders.MinBy(z => z.Weight);
var heaviest = orders.MaxBy(z => z.Weight);
WriteLine($"Lightest: {lightest}");
WriteLine($"Heaviest: {heaviest}");

// Find в LinkedList и Find / FirstOrDefault в List
var foundNode = dispatchQueue.Find(z3);
if (foundNode != null)
{
    WriteLine($"Found in LinkedList: {foundNode.Value}");
    dispatchQueue.Remove(foundNode);
}

var firstHeavy = orders.Find(z => z.Weight > 10);
WriteLine($"First order > 10kg (Find): {firstHeavy}");

// Any (аналог std::any_of)
bool hasSpecial = orders.Any(z => z.How);
WriteLine($"Any special orders? {hasSpecial}");

// Копирование и фильтрация: FindAll / Where (аналог copy / copy_if)
List<Zakaz> archiveCopy = new(orders);
List<Zakaz> specialOrders = orders.FindAll(z => z.How);
WriteLine($"Copied special orders count (FindAll): {specialOrders.Count}");

// Select (аналог std::transform)
var orderCosts = orders.Select(z =>
{
    if (z.Weight > 20) return Cost.BaseTariffs[2];
    if (z.How) return Cost.BaseTariffs[1];
    return Cost.BaseTariffs[0];
}).ToList();
PrintCollection("Calculated costs (Select)", orderCosts);

// Цепочка LINQ Where + Select (аналог std::views::filter | std::views::transform)
var heavySpecialIds = orders
    .Where(z => z.How && z.Weight >= 15)
    .Select(z => z.Id);
PrintCollection("IDs of heavy special orders (LINQ)", heavySpecialIds);

// RemoveAll (аналог remove_if + erase)
orders.RemoveAll(z => z.Weight < 5);
WriteLine($"Orders remaining after RemoveAll (weight >= 5kg): {orders.Count}");

// ---------------------------------------------------------
// 5. ЗАХВАТ ПЕРЕМЕННЫХ В C# (всегда по ссылке!) + захват this
// ---------------------------------------------------------
WriteLine("\n--- 5. Variable Capture in C# ---");

int weightThreshold = 10;
Func<Zakaz, bool> checkThreshold = z => z.Weight > weightThreshold;

weightThreshold = 20; // меняем переменную ПОСЛЕ создания лямбды

WriteLine("Threshold changed 10 -> 20 after lambda creation:");
WriteLine($"  C# lambda captures outer variable by reference (checks > 20): {archiveCopy.Count(checkThreshold)}");

// Захват this внутри метода класса
var clientWithOrders = new FClient("Dmitry");
clientWithOrders.MakeZakazWithWeight(false, 4);
clientWithOrders.MakeZakazWithWeight(true, 18);
clientWithOrders.PrintHeavyOrders(10);

// ---------------------------------------------------------
// 3. PATTERN MATCHING С RECORD-ТИПАМИ (аналог std::variant)
// ---------------------------------------------------------
WriteLine("\n--- 3. Pattern Matching (PaymentMethod) ---");

List<PaymentMethod> payments = new()
{
    new CashPayment(new Cost(30000)),
    new CardPayment(new Cost(60000), "8841"),
    new CorporateBill("GmbH Random", "INV-2026-09")
};

foreach (var p in payments)
{
    string info = p switch
    {
        CashPayment cash => $"Paid by Cash: {cash.Amount}",
        CardPayment card => $"Paid by Card (*{card.CardMask}): {card.Amount}",
        CorporateBill bill => $"Corporate invoice #{bill.InvoiceNumber} for {bill.CompanyName}",
        _ => "Unknown payment"
    };
    WriteLine($"  {info}");
}

// ---------------------------------------------------------
// 6. ДЕЛЕГАТ Func<Zakaz, bool> В ПОЛЕ (аналог std::function)
// ---------------------------------------------------------
WriteLine("\n--- 6. Delegate Func<Zakaz, bool> in field ---");

Kurier bikeCourier = new("Alex", new AbilityBicycle(), z => z.Weight <= 5);
bikeCourier.CheckAbility(z1); // 5 кг -> ABLE
bikeCourier.CheckAbility(z2); // 25 кг -> NOT ABLE

WriteLine("Updating courier policy via lambda...");
bikeCourier.AbilityPolicy = z => z.Weight <= 30;
bikeCourier.CheckAbility(z2); // 25 кг -> теперь ABLE!

bikeCourier.Dispose();
WriteLine("\n=== END OF C# DEMO ===");
