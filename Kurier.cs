namespace DeliveryApp
{
    public interface IAbility
    {
        public bool Ability();
    }

    public class AbilityBicycle : IAbility
    {
        public bool Ability()
        {
            return false;
        }
    }

    public class AbilityCar : IAbility
    {
        public bool Ability()
        {
            return true;
        }
    }

    public class Kurier : IComparable<Kurier>
    {
        private const int Limit = 2;
        private int _activeCount = 0;
        private Zakaz[] _zList = new Zakaz[Limit];
        public string _name { get; private set; }
        private IAbility _ability;

        public string JobGoal { get; set; } = "Коплю на инфинити";

        public Kurier(string name, IAbility ability)
        {
            _name = name;
            _ability = ability;
            Console.WriteLine($"Kurier {_name} online");
        }

        public void GetZakaz(Zakaz z)
        {
            if (_activeCount < Limit)
            {
                _zList[_activeCount] = z;
                Console.WriteLine($"Courier {_name} got delivery #{z.Id}");
                _activeCount += 1;
            }
            else
            {
                Console.WriteLine($"Courier {_name} tried to get more delivery than he given!");
            }
        }

        public override string ToString()
        {
            string status = "";

            for (int i = 0; i < Limit; i++)
            {
                if ((_zList[i] != null) && (_zList[i].Id > 0))
                {
                    status += $"Zakaz #{_zList[i].Id} is handled";
                }
                else
                {
                    status += $"{i}th Zakaz was lost";
                }

                if(i != (Limit - 1))
                {
                    status += "\n";
                }
            }

            return $"{status}";
        }

        public void Dispose()
        {
            Console.WriteLine($"Kurier {_name} offline");
        }

        public bool CheckAbility(Zakaz z)
        {
            return _ability.Ability();
        }

        public int CompareTo(Kurier? other) => string.Compare(_name, other?._name, StringComparison.CurrentCulture);
    }
}