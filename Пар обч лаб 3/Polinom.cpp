#include "Header.h"

void runPolynomialTask()
{
    int N;

    cout << "\n====================================\n";
    cout << "          OBCHYSLENNIA POLINOMA\n";
    cout << "====================================\n";

    cout << "Vvedit rozmir masyviv (10000 - 1000000): ";
    cin >> N;

    if (cin.fail() || N < 10000 || N > 1000000)
    {
        cout << "Pomylka! Nekorektnyi rozmir masyvu.\n";

        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');

        return;
    }

    cout << "\nFormula:\n";
    cout << "C[i] = 0.001*A[i]^4 - 0.02*A[i]^3"
        << " + 0.3*A[i]^2 - A[i] + 2.0\n";

    cout << "Kilkist elementiv: " << N << endl;

    double* A = new double[N];
    double* B = new double[N];
    double* C = new double[N];
    double* C2 = new double[N];

    // Zapovnennia masyviv vypadkovymy chyslamy
    for (int i = 0; i < N; i++)
    {
        A[i] = (double)rand() / RAND_MAX * 10;
        B[i] = (double)rand() / RAND_MAX * 10;
    }

    cout << "\nZghenerovani znachennia (pershi 5):\n";

    for (int i = 0; i < 5; i++)
    {
        cout << "A[" << i << "] = " << A[i]
            << "\tB[" << i << "] = " << B[i] << endl;
    }

    // Poslidovne obchyslennia
    cout << "\n========== POSLIDOVNE OBCHYSLENNIA ==========\n";

    double start = omp_get_wtime();

    for (int i = 0; i < N; i++)
    {
        C[i] = 0.001 * A[i] * A[i] * A[i] * A[i]
            - 0.02 * A[i] * A[i] * A[i]
            + 0.3 * A[i] * A[i]
            - A[i] + 2.0;
    }

    double time1 = omp_get_wtime() - start;

    cout << "Chas poslidovnogo vykonannia: "
        << time1 << " sekund\n";

    // Paralelne obchyslennia
    int threads[2] = { 2, 4 };

    // Vymknennia dynamichnoi zminy kilkosti potokiv
    omp_set_dynamic(0);

    for (int t = 0; t < 2; t++)
    {
        int p = threads[t];

        double* threadTime = new double[p]();

        int actualThreadsCount = 0;

        cout << "\n========== PARALELNE OBCHYSLENNIA ==========\n";
        cout << "Zaproshena kilkist potokiv: " << p << endl;

        start = omp_get_wtime();

#pragma omp parallel num_threads(p) shared(actualThreadsCount, threadTime, C2, A, N)
        {
            int id = omp_get_thread_num();
            int actualThreads = omp_get_num_threads();

#pragma omp single
            {
                actualThreadsCount = actualThreads;
            }

            double threadStart = omp_get_wtime();

            // Rozpodil indeksiv mizh potokamy
            int startIndex = id * N / actualThreads;
            int endIndex = (id + 1) * N / actualThreads;

            // Obchyslennia vlasnoi chastyny masyvu
            for (int i = startIndex; i < endIndex; i++)
            {
                C2[i] = 0.001 * A[i] * A[i] * A[i] * A[i]
                    - 0.02 * A[i] * A[i] * A[i]
                    + 0.3 * A[i] * A[i]
                    - A[i] + 2.0;
            }

            threadTime[id] = omp_get_wtime() - threadStart;
        }

        double time2 = omp_get_wtime() - start;

        cout << "Faktychna kilkist potokiv: "
            << actualThreadsCount << endl;

        // Vyvedennia chasu kozhnoho potoku
        cout << fixed << setprecision(9);

        for (int i = 0; i < actualThreadsCount; i++)
        {
            cout << "Chas potoku " << i + 1 << ": "
                << threadTime[i] << " sekund\n";
        }

        cout << "Zagalnyi chas vykonannia: "
            << time2 << " sekund\n";

        if (time2 > 0)
        {
            cout << "Pryskorennia: "
                << time1 / time2 << endl;
        }

        // Perevirka rezultativ
        bool correct = true;

        for (int i = 0; i < N; i++)
        {
            if (fabs(C[i] - C2[i]) > 1e-6)
            {
                correct = false;
                break;
            }
        }

        if (correct)
            cout << "Perevirka: rezultaty zbigayutsia.\n";
        else
            cout << "Perevirka: rezultaty vidrizniaiutsia!\n";

        delete[] threadTime;
    }

    // Vyvedennia pershykh 5 rezultativ
    cout << "\n========== REZULTATY OBCHYSLENNIA ==========\n";

    cout << fixed << setprecision(6);

    for (int i = 0; i < 5; i++)
    {
        cout << "i = " << i
            << " | A[i] = " << A[i]
            << " | B[i] = " << B[i]
            << " | C[i] = " << C[i] << endl;
    }

    // Zvilnennia pam'iati
    delete[] A;
    delete[] B;
    delete[] C;
    delete[] C2;
}