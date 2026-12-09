namespace DeliveryApp
{
    public class Manager<T> where T : IMakeZakaz
    {
        private readonly List<T> _items = new();
        public void Add(T item) => _items.Add(item);
        public T this[int index] => _items[index];
        public int Count => _items.Count;
        public List<T> ReleaseAll()
        {
            var released = new List<T>(_items);
            _items.Clear();
            return released;
        }
        public void TakeAll<U>(Manager<U> other) where U : T
        {
            _items.AddRange(other.ReleaseAll().Cast<T>());
        }
    }
}