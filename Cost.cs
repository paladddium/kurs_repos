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
    }
}