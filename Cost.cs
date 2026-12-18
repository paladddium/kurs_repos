namespace DeliveryApp
{
    public readonly struct Cost : IEquatable<Cost>, IComparable<Cost>
    {
        internal long Kopecks { get; }
        public Cost(long kopecks) => Kopecks = kopecks;

        public static Cost operator +(Cost left, Cost right) =>
            new(left.Kopecks + right.Kopecks);

        public static bool operator ==(Cost left, Cost right) =>
            left.Kopecks == right.Kopecks;
        public static bool operator !=(Cost left, Cost right) =>
            !(left == right);

        public bool Equals(Cost other) => this == other;
        public override bool Equals(object? obj) =>
            obj is Cost other && Equals(other);
        public override int GetHashCode() => Kopecks.GetHashCode();
        public int CompareTo(Cost other) => Kopecks.CompareTo(other.Kopecks);
        public override string ToString() =>
            $"{Kopecks / 100},{Kopecks % 100:D2} руб.";

        // Массив фиксированных тарифов (аналог std::array)
        public static readonly Cost[] BaseTariffs =
        {
            new Cost(30000),  // Standard
            new Cost(60000),  // Express
            new Cost(100000)  // Heavy
        };

        // Аналог std::span<const Cost>
        public static Cost CalcTotalCost(ReadOnlySpan<Cost> costs)
        {
            Cost total = new(0);
            foreach (var c in costs)
            {
                total += c;
            }
            return total;
        }
    }

    // Иерархия record-типов для pattern matching (аналог std::variant)
    public abstract record PaymentMethod;
    public sealed record CashPayment(Cost Amount) : PaymentMethod;
    public sealed record CardPayment(Cost Amount, string CardMask) : PaymentMethod;
    public sealed record CorporateBill(string CompanyName, string InvoiceNumber) : PaymentMethod;
}
