#include <iostream>
#include <Windows.h>
#include <cmath>

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    double a = 0.0;
    double b = 1.0;
    double mainIntegrl = std::exp(1.0) - std::exp(0.0);

    double Mid = 0.0;
    double Trapic = 0.0;
    double Simpson = 0.0;

    std::cout << "Точное значение: " << mainIntegrl << "\n\n";

    for (int n = 4; n <= 64; n *= 2)
    {

        double h = (b - a) / n;

        double sumMid = 0.0;
        for (int i = 0; i < n; i++)
        {

            double x = a + h * (i + 0.5);
            sumMid += std::exp(x);

        }

        double integralMid = sumMid * h;
        double abslMid = std::fabs(mainIntegrl - integralMid);

        double sumTrapic = (std::exp(a) + std::exp(b)) / 2.0;

        for (int i = 1; i < n; i++)
        {
            double x = a + h * i;
            sumTrapic += std::exp(x);
        }

        double integralTrapic = sumTrapic * h;
        double abslTrapic = std::fabs(mainIntegrl - integralTrapic);

        double sumBardSimp = std::exp(a) + std::exp(b);

        for (int i = 1; i < n; i++)
        {
            double x = a + h * i;
            if (i % 2 == 0)
            {
                sumBardSimp += 2.0 * std::exp(x);
            }
            else
            {
                sumBardSimp += 4.0 * std::exp(x);
            }
        }

        double integralSimp = sumBardSimp * (h / 3.0);
        double abslSimp = std::fabs(mainIntegrl - integralSimp);

        std::cout << "n = " << n;

        std::cout << "\nСредние = " << integralMid
            << ", абсолют = " << abslMid;

        if (n > 4)
        {
            std::cout << ", Ratio = " << (Mid / abslMid);
        }

        std::cout << "\nТрапеции = " << integralTrapic
            << ", абсолют = " << abslTrapic;

        if (n > 4)
        {
            std::cout << ", Ratio = " << (Trapic / abslTrapic);
        }

        std::cout << "\nСимпсон = " << integralSimp
            << ", абсолют = " << abslSimp;
        if (n > 4)
        {
            std::cout << ", Ratio = " << (Simpson / abslSimp);
        }
        std::cout << "\n\n";

        Mid = abslMid;
        Trapic = abslTrapic;
        Simpson = abslSimp;
    }
    return 0;
}
