using System.Numerics;

namespace DeliveryApp
{
    public static class Calculator
    {
        public static double CalcCost<T>(T cost, T kef) where T : INumber<T>
        {
            return double.CreateChecked(cost) * double.CreateChecked(kef);
        }
    }
}
