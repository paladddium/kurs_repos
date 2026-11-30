namespace DeliveryApp
{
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

        public abstract void MakeZakaz(bool how = false);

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
    }


    public class FClient : BaseClient
    {
        public FClient(string Name) : base(Name) {}

        public override void MakeZakaz(bool how)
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
    }

    public sealed class UClient : BaseClient
    {
        public UClient(string Name) : base(Name) { }

        public override void MakeZakaz(bool how)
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
}