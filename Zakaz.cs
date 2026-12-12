namespace DeliveryApp
{
    public class Zakaz
    {
        private static int globalID = 0;
        public int Weight { get; private set; } = 0;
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
            if (how)
            {
                Console.WriteLine($"Delivery #{Id} is special");
            }
            Console.WriteLine($"Delivery described #{Id}");
        }

        public void FormZakaz(bool how, int weight)
        {
            Id = IncrementID();
            How = how;
            Weight = weight;
            if (how)
            {
                Console.WriteLine($"Delivery #{Id} is special");
            }
            Console.WriteLine($"Delivery described #{Id} and has weight: {Weight} kg");
        }

        public override string ToString()
        {
            return $"Zakaz #{Id} (special={How}, weight={Weight}kg, alive={_isAlive})";
        }

        public bool CheckAbility(Kurier kur)
        {
            return kur.CheckAbility(this);
        }

        public override bool Equals(object? obj) => obj is Zakaz other && Id == other.Id;
        public override int GetHashCode() => Id.GetHashCode();
    }
}
