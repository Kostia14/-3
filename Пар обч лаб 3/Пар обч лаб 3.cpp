#include "Header.h"

int main()
{
    srand((unsigned int)time(0));
    omp_set_dynamic(0);

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       PARALELNI OBCHISLENNIA\n";
        cout << "====================================\n";
        cout << "1 - Obchyslennia polinoma\n";
        cout << "2 - Algorytm Floida - Vorshella\n";
        cout << "0 - Vykhid\n";
        cout << "\nVash vybir: ";

        cin >> choice;

        if (cin.fail())
        {
            cout << "Pomylka! Vvedit tsile chyslo.\n";

            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');

            continue;
        }

        switch (choice)
        {
        case 1:
            runPolynomialTask();
            break;

        case 2:
            runFloydTask();
            break;

        case 0:
            cout << "\nRobotu programy zaversheno.\n";
            break;

        default:
            cout << "Nekorektnyi vybir! Sprobuyte shche raz.\n";
        }

    } while (choice != 0);

    return 0;
}