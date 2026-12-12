namespace DeliveryApp
{
    public class Zakaz
    {
        private static int globalID = 0;
        private int _weight = 0;
        public int Id { get; private set; } = 0;
        private bool _isAlive = false;
        public bool How { get; private set; } = false;

        private static int IncrementID()
        {
            return ++globalID;
        }

        public Zakaz(int id2)
        {
            Id = id2;
            _isAlive = true;
            Console.WriteLine($"Delivery created #{Id}");
        }

        public void FormZakaz(bool how)
        {
            Id = IncrementID();
            How = how;
            if(how)
            {
                Console.WriteLine($"Delivery #{Id} is special");
            }
            Console.WriteLine($"Delivery described #{Id}");
        }

        public void FormZakaz(bool how, int weight)
        {
            Id = IncrementID();
            How = how;
            _weight = weight;
            if (how)
            {
                Console.WriteLine($"Delivery #{Id} is special");
            }
            Console.WriteLine($"Delivery described #{Id} and has weight: {_weight} kg");
        }

        public override string ToString()
        {
            string status = $"Delivery #{Id}" + (_isAlive ? " is alive!" : " is closed");
            return $"{status}";
        }

        public bool CheckAbility(Kurier kur)
        {
            return kur.CheckAbility(this);
        }

        public override bool Equals(object? obj) => obj is Zakaz other && Id == other.Id;
        public override int GetHashCode() => Id.GetHashCode();
    }
}