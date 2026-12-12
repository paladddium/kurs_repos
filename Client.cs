namespace DeliveryApp
{
    public interface IMakeZakaz
    {
        public abstract void MakeZakaz(bool how = false);
    }

    public abstract class BaseClient
    {
        protected const int Limit = 2;
        protected List<Zakaz> _zList = new();
        protected string _name;

        public string Name => _name;

        public BaseClient(string Name)
        {
            _name = Name;
            Console.WriteLine($"Client #{_name} online");
        }

        public void GiveZakaz(int index, Kurier kur)
        {
            if (index >= 0 && index < _zList.Count)
            {
                kur.GetZakaz(_zList[index]);
            }
        }

        public void PrintZakaz(int index)
        {
            if (index >= 0 && index < _zList.Count)
            {
                Console.WriteLine(_zList[index]);
            }
        }

        // Демонстрация неявного захвата this в лямбда-выражении
        public void PrintHeavyOrders(int minWeight)
        {
            var heavy = _zList.FindAll(z =>
            {
                Console.WriteLine($"  [Client {_name}] checking {z}"); // неявный захват this._name
                return z.Weight >= minWeight;
            });
            Console.WriteLine($"Client {_name} has {heavy.Count} orders >= {minWeight}kg");
        }

        public virtual string About()
        {
            return "It`s BaseClient about\n";
        }

        public BaseClient ShallowCopy() => (BaseClient)MemberwiseClone();

        public BaseClient DeepCopy()
        {
            var copy = (BaseClient)MemberwiseClone();
            copy._zList = new List<Zakaz>();
            foreach (var z in _zList)
            {
                copy._zList.Add(new Zakaz(z.Id));
            }
            return copy;
        }

        public void ConnectEarly()
        {
            Console.WriteLine("EARLY CONNECT! BaseClient\n");
        }

        public virtual void ConnectLate()
        {
            Console.WriteLine("LATE CONNECT! BaseClient\n");
        }

        public override string ToString() => About();
    }

    public class FClient : BaseClient, IMakeZakaz
    {
        public FClient(string Name) : base(Name) { }

        public void MakeZakaz(bool how = false)
        {
            if (_zList.Count < Limit)
            {
                var z = new Zakaz(0);
                z.FormZakaz(how);
                _zList.Add(z);
            }
            else
            {
                throw new NoNewOrdersAvailableException(_name);
            }
        }

        public void MakeZakazWithWeight(bool how, int weight)
        {
            if (_zList.Count < Limit)
            {
                var z = new Zakaz(0);
                z.FormZakaz(how, weight);
                _zList.Add(z);
            }
            else
            {
                throw new NoNewOrdersAvailableException(_name);
            }
        }

        public override string About()
        {
            string a = base.About();
            string b = "It`s FClient about\n";
            return (a + b);
        }

        public new void ConnectEarly()
        {
            Console.WriteLine("EARLY CONNECT! FClient\n");
        }

        public override void ConnectLate()
        {
            Console.WriteLine("LATE CONNECT! FClient\n");
        }
    }

    public sealed class UClient : BaseClient, IMakeZakaz
    {
        public UClient(string Name) : base(Name) { }

        public void MakeZakaz(bool how = false)
        {
            if (_zList.Count < Limit)
            {
                var z = new Zakaz(0);
                z.FormZakaz(how);
                _zList.Add(z);
            }
            else
            {
                throw new NoNewOrdersAvailableException(_name);
            }
        }

        public override string About()
        {
            return "It`s UClient about\n";
        }
    }

    public class GuestClient : BaseClient
    {
        public GuestClient(string Name) : base(Name) { }
    }
}
