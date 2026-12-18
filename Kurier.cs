namespace DeliveryApp
{
    public interface IAbility
    {
        public bool Ability();
    }

    public class AbilityBicycle : IAbility
    {
        public bool Ability() => false;
    }

    public class AbilityCar : IAbility
    {
        public bool Ability() => true;
    }

    public class Kurier : IComparable<Kurier>
    {
        private const int Limit = 2;
        private List<Zakaz> _zList = new();
        public string _name { get; private set; }
        private IAbility _ability;

        // Поле-делегат (аналог std::function)
        public Func<Zakaz, bool>? AbilityPolicy { get; set; }

        public string JobGoal { get; set; } = "Коплю на инфинити";

        public Kurier(string name, IAbility ability, Func<Zakaz, bool>? policy = null)
        {
            _name = name;
            _ability = ability;
            AbilityPolicy = policy;
            Console.WriteLine($"Kurier {_name} online");
        }

        public void GetZakaz(Zakaz z)
        {
            if (_zList.Count < Limit)
            {
                _zList.Add(z);
                Console.WriteLine($"Courier {_name} got delivery #{z.Id}");
            }
            else
            {
                Console.WriteLine($"Courier {_name} tried to get more delivery than he given!");
            }
        }

        public override string ToString()
        {
            if (_zList.Count == 0) return $"Kurier {_name}: no active orders";
            return string.Join("\n", _zList.Select(z => $"Zakaz #{z.Id} is handled"));
        }

        public void Dispose()
        {
            Console.WriteLine($"Kurier {_name} offline");
        }

        public bool CheckAbility(Zakaz z)
        {
            bool canDeliver = AbilityPolicy != null ? AbilityPolicy(z) : _ability.Ability();
            Console.WriteLine($"Kurier {_name} is {(canDeliver ? "ABLE" : "NOT ABLE")} to realize #{z.Id} zakaz");
            return canDeliver;
        }

        public int CompareTo(Kurier? other) =>
            string.Compare(_name, other?._name, StringComparison.CurrentCulture);
    }
}
