namespace DeliveryApp
{
    public interface IMakeZakaz
    {
        public abstract void MakeZakaz(bool how = false);
    }

    public abstract class BaseClient
    {
        protected const int Limit = 2;
        protected int _activeCount = 0;
        protected Zakaz[] _zList = new Zakaz[Limit];
        protected string _name;

        public BaseClient(string Name)
        {
            _name = Name;
            Console.WriteLine($"Client #{_name} online");
            for (int i = 0; i < Limit; i++)
            {
                _zList[i] = new Zakaz(0);
            }
        }

        public void GiveZakaz(int id, Kurier kur)
        {
            if ((id >= 0) && (id < _activeCount))
            {
                kur.GetZakaz(_zList[id]);
            }
        }

        public void PrintZakaz(int id)
        {
            if ((id >= 0) && (id < Limit))
            {
                Console.WriteLine(_zList[id]);
            }
        }

        public virtual string About()
        {
            return "It`s BaseClient about\n";
        }

        public BaseClient ShallowCopy() => (BaseClient)MemberwiseClone();

        public BaseClient DeepCopy()
        {
            var copy = (BaseClient)MemberwiseClone();
            copy._zList = new Zakaz[Limit];
            for(int i = 0; i < Limit; i++)
            {
                if (_zList[i] != null)
                {
                    copy._zList[i] = new Zakaz(_zList[i].Id);
                }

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
    }


    public class FClient : BaseClient, IMakeZakaz
    {
        public FClient(string Name) : base(Name) {}

        public void MakeZakaz(bool how = false)
        {
            if (_activeCount < Limit)
            {
                _zList[_activeCount].FormZakaz();
                _activeCount += 1;
            }
            else
            {
                Console.WriteLine($"Client {_name} tried to get more delivery than he given!");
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
            if (_activeCount < Limit)
            {
                _zList[_activeCount].FormZakaz(how);
                _activeCount += 1;
            }
            else
            {
                Console.WriteLine($"Client {_name} tried to get more delivery than he given!");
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