public class NoNewOrdersAvailableException : Exception
{
    public NoNewOrdersAvailableException(string title)
    : base($"Client {title} cant more order") { }
}