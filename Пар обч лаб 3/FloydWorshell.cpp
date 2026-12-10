#include "Header.h"
#include <climits>

const int MAX = 100;
const long long INF = LLONG_MAX / 4;

int n = 0;

long long original[MAX][MAX];
long long dist[MAX][MAX];

int nextVertex[MAX][MAX];

//Перевірка та зчитування цілого числа
bool readInteger(int& number)
{
    string value;

    if (!(cin >> value))
        return false;

    try
    {
        size_t pos;
        long long temp = stoll(value, &pos);

        if (pos != value.length() ||
            temp < INT_MIN || temp > INT_MAX)
            return false;

        number = (int)temp;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

//Безпечне додавання відстаней
long long safeAdd(long long a, long long b)
{
    if (a == INF || b == INF)
        return INF;

    if (b > 0 && a > INF - b)
        return INF;

    if (b < 0 && a < -INF - b)
        return -INF;

    return a + b;
}

//Перевірка значення матриці
bool parseDistance(string value, long long& number)
{
    if (value == "INF" || value == "inf" ||
        value == "Inf" || value == "-")
    {
        number = INF;
        return true;
    }

    try
    {
        size_t pos;
        long long temp = stoll(value, &pos);

        if (pos != value.length() ||
            temp < -1000000000LL ||
            temp > 1000000000LL)
            return false;

        number = temp;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// Введення початкової матриці
bool inputMatrix()
{
    int newN;

    cout << "\nVvedit kilkist vershyn (2 - 100): ";

    if (!readInteger(newN) || newN < 2 || newN > MAX)
    {
        cout << "Pomylka! Nekorektna kilkist vershyn.\n";
        return false;
    }

    long long temp[MAX][MAX];
    bool correct = true;

    cout << "\nVvedit matrytsiu vidstanei.\n";
    cout << "Dlia vidsutnoho rebra vvedit INF.\n";
    cout << "Na holovnii diagonali maiut buty nuli.\n\n";

    for (int i = 0; i < newN; i++)
    {
        for (int j = 0; j < newN; j++)
        {
            string value;

            if (!(cin >> value))
            {
                cout << "Pomylka chytannia matrytsi.\n";
                return false;
            }

            if (!parseDistance(value, temp[i][j]))
            {
                cout << "Nekorektne znachennia: " << value << endl;
                correct = false;
                temp[i][j] = INF;
            }

            if (i == j && temp[i][j] != 0)
            {
                cout << "Pomylka! Diagonalni elementy maiut buty nuliamy.\n";
                correct = false;
            }
        }
    }

    if (!correct)
    {
        cout << "Matrytsia ne pryiniata. Vvedit yii shche raz.\n";
        return false;
    }

    n = newN;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            original[i][j] = temp[i][j];
        }
    }

    return true;
}

//Ініціалізація робочих матриць
void initialize()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            dist[i][j] = original[i][j];

            if (i == j)
                nextVertex[i][j] = i;
            else if (original[i][j] != INF)
                nextVertex[i][j] = j;
            else
                nextVertex[i][j] = -1;
        }
    }
}

//Послідовний алгоритм Флойда-Воршелла
void floyd()
{
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (dist[i][k] != INF && dist[k][j] != INF)
                {
                    long long newDistance =
                        safeAdd(dist[i][k], dist[k][j]);

                    if (newDistance < dist[i][j])
                    {
                        dist[i][j] = newDistance;
                        nextVertex[i][j] = nextVertex[i][k];
                    }
                }
            }
        }
    }
}

//Паралельний алгоритм Флойда-Воршелла
int floydParallel(int p, double threadTime[])
{
    long long row[MAX];
    long long col[MAX];
    int nextCol[MAX];

    int actualThreadsCount = 0;

    //Забороняємо OpenMP динамічно змінювати кількість потоків
    omp_set_dynamic(0);

    double totalStart = omp_get_wtime();

#pragma omp parallel num_threads(p) shared(row, col, nextCol, dist, nextVertex, threadTime, actualThreadsCount)
    {
        int id = omp_get_thread_num();

#pragma omp single
        {
            actualThreadsCount = omp_get_num_threads();
        }

        double threadStart = omp_get_wtime();

        for (int k = 0; k < n; k++)
        {
            //Копіюємо рядок і стовпець
#pragma omp single
            {
                for (int i = 0; i < n; i++)
                {
                    row[i] = dist[k][i];
                    col[i] = dist[i][k];
                    nextCol[i] = nextVertex[i][k];
                }
            }

            //Розподіляємо обчислення між потоками
#pragma omp for collapse(2)
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    if (col[i] != INF && row[j] != INF)
                    {
                        long long newDistance =
                            safeAdd(col[i], row[j]);

                        if (newDistance < dist[i][j])
                        {
                            dist[i][j] = newDistance;
                            nextVertex[i][j] = nextCol[i];
                        }
                    }
                }
            }
        }

        //Час потоку разом із часом синхронізації
        threadTime[id] = omp_get_wtime() - threadStart;
    }

    double totalTime = omp_get_wtime() - totalStart;

    cout << fixed << setprecision(9);

    cout << "Faktychna kilkist potokiv: "
        << actualThreadsCount << endl;

    cout << "Zagalnyi chas vykonannia programy: "
        << totalTime << " sekund\n";

    return actualThreadsCount;
}

//Перевірка на від'ємний цикл
bool negativeCycle()
{
    for (int i = 0; i < n; i++)
    {
        if (dist[i][i] < 0)
            return true;
    }

    return false;
}

//Побудова матриці повних найкоротших шляхів
void buildPathMatrix(string paths[MAX][MAX])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (nextVertex[i][j] == -1)
            {
                paths[i][j] = "INF";
                continue;
            }

            string path = to_string(i + 1);
            int current = i;
            int count = 0;

            while (current != j && count < n)
            {
                current = nextVertex[current][j];

                if (current < 0 || current >= n)
                    break;

                path += "->" + to_string(current + 1);
                count++;
            }

            if (current == j)
                paths[i][j] = path;
            else
                paths[i][j] = "ERROR";
        }
    }
}

//Виведення матриці мінімальних відстаней
void printDistanceMatrix()
{
    cout << "\nMATRYTSIA MINIMALNYKH VIDSTANEI:\n";

    cout << setw(7) << " ";

    for (int j = 0; j < n; j++)
        cout << setw(10) << j + 1;

    cout << endl;

    for (int i = 0; i < n; i++)
    {
        cout << setw(7) << i + 1;

        for (int j = 0; j < n; j++)
        {
            if (dist[i][j] == INF)
                cout << setw(10) << "INF";
            else
                cout << setw(10) << dist[i][j];
        }

        cout << endl;
    }
}

//Виведення матриці найкоротших шляхів
void printPathMatrix(string paths[MAX][MAX])
{
    cout << "\nMATRYTSIA NAIKOROTSHYKH SHLIAKHIV:\n";

    cout << setw(7) << " ";

    for (int j = 0; j < n; j++)
        cout << setw(18) << j + 1;

    cout << endl;

    for (int i = 0; i < n; i++)
    {
        cout << setw(7) << i + 1;

        for (int j = 0; j < n; j++)
        {
            cout << setw(18) << paths[i][j];
        }

        cout << endl;
    }
}

//Виведення обох матриць
void printAllMatrices()
{
    string paths[MAX][MAX];

    buildPathMatrix(paths);

    printPathMatrix(paths);
    printDistanceMatrix();
}

//Виведення одного найкоротшого шляху
void printPath(int start, int finish)
{
    if (nextVertex[start][finish] == -1)
    {
        cout << "Shliakh mizh vershynamy ne isnuie.\n";
        return;
    }

    cout << "Naikorotshyi shliakh: ";

    int current = start;
    cout << current + 1;

    int count = 0;

    while (current != finish && count < n)
    {
        current = nextVertex[current][finish];

        if (current < 0 || current >= n)
        {
            cout << "\nPomylka pobudovy shliakhu.\n";
            return;
        }

        cout << " -> " << current + 1;
        count++;
    }

    if (current != finish)
    {
        cout << "\nPomylka pobudovy shliakhu.\n";
        return;
    }

    cout << "\nMinimalna vidstan: "
        << dist[start][finish] << endl;
}

//Виведення списку суміжностей
void printAdjacencyList()
{
    cout << "\nSPYSOK SUMIZHNOSTI:\n";

    for (int i = 0; i < n; i++)
    {
        cout << i + 1 << ": ";

        bool hasEdges = false;

        for (int j = 0; j < n; j++)
        {
            if (original[i][j] != INF && i != j)
            {
                cout << j + 1
                    << " (" << original[i][j] << ") ";

                hasEdges = true;
            }
        }

        if (!hasEdges)
            cout << "Nemaie reber";

        cout << endl;
    }
}

//Порівняння результатів
bool compareResults(
    long long distance1[MAX][MAX],
    int path1[MAX][MAX])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (distance1[i][j] != dist[i][j] ||
                path1[i][j] != nextVertex[i][j])
            {
                return false;
            }
        }
    }

    return true;
}

//Виконання всіх режимів пошуку
void runFloydTask()
{
    cout << fixed << setprecision(9);

    bool hasGraph = false;

    while (true)
    {
        cout << "\n====================================\n";
        cout << "       ALGORITHM FLOID - VORSHELL\n";
        cout << "====================================\n";

        if (hasGraph)
            cout << "Graph zavantazheno. Vershyn: " << n << endl;
        else
            cout << "Graph ne zavantazheno.\n";

        cout << "\n1 - Vvesty novu matrytsiu\n";
        cout << "2 - Pokazaty spysok sumizhnosti\n";
        cout << "3 - Naikorotshi shliakhy mizh vsima vershynamy\n";
        cout << "4 - Shliakh mizh dvoma vershynamy\n";
        cout << "0 - Povernutysia do holovnoho meniu\n";

        int choice;

        cout << "\nVash vybir: ";

        if (!readInteger(choice))
        {
            if (cin.eof())
                return;

            cout << "Pomylka! Vvedit tsile chyslo.\n";
            continue;
        }

        if (choice == 0)
            return;

        //Введення нової матриці
        if (choice == 1)
        {
            hasGraph = false;

            if (inputMatrix())
            {
                hasGraph = true;
                cout << "\nMatrytsiu uspishno zavantazheno.\n";
            }

            continue;
        }

        //Перевірка наявності коректного графа
        if (!hasGraph)
        {
            cout << "Spochatku vvedit korektnu matrytsiu grafa.\n";
            continue;
        }

        if (choice == 2)
        {
            printAdjacencyList();
            continue;
        }

        if (choice != 3 && choice != 4)
        {
            cout << "Nekorektnyi vybir!\n";
            continue;
        }

        int startVertex = -1;
        int finishVertex = -1;

        if (choice == 4)
        {
            cout << "Vvedit pochatkovu vershynu (1 - "
                << n << "): ";

            if (!readInteger(startVertex) ||
                startVertex < 1 || startVertex > n)
            {
                cout << "Pomylka! Nekorektna pochatkova vershyna.\n";
                continue;
            }

            cout << "Vvedit kintsevu vershynu (1 - "
                << n << "): ";

            if (!readInteger(finishVertex) ||
                finishVertex < 1 || finishVertex > n)
            {
                cout << "Pomylka! Nekorektna kintseva vershyna.\n";
                continue;
            }

            startVertex--;
            finishVertex--;
        }

        //Послідовне виконання
        initialize();

        cout << "\n========== POSLIDOVNE VYKONANNIA ==========\n";

        double sequentialStart = omp_get_wtime();

        floyd();

        double sequentialTime =
            omp_get_wtime() - sequentialStart;

        cout << "Chas osnovnoho potoku: "
            << sequentialTime << " sekund\n";

        //Перевірка на від'ємний цикл
        if (negativeCycle())
        {
            cout << "\nNEGATIVE CYCLE DETECTED!\n";
            cout << "Robotu z potochnym grafom zupyneno.\n";
            cout << "Vvedit inshyi graph dlia prodovzhennia.\n";

            hasGraph = false;
            continue;
        }

        //Збереження послідовних результатів
        long long sequentialDist[MAX][MAX];
        int sequentialNext[MAX][MAX];

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                sequentialDist[i][j] = dist[i][j];
                sequentialNext[i][j] = nextVertex[i][j];
            }
        }

        cout << "\n========== POSLIDOVNI REZULTATY ==========\n";

        if (choice == 3)
        {
            printAllMatrices();
        }
        else
        {
            printPath(startVertex, finishVertex);
        }

        //Паралельне виконання
        int threads[2] = { 2, 4 };

        for (int t = 0; t < 2; t++)
        {
            int p = threads[t];

            initialize();

            double threadTime[4] = { 0, 0, 0, 0 };

            cout << "\n========== PARALELNE VYKONANNIA ==========\n";
            cout << "Kilkist potokiv: " << p << endl;

            int actualThreads = floydParallel(p, threadTime);

            for (int i = 0; i < actualThreads; i++)
            {
                cout << "Chas potoku " << i + 1 << ": "
                    << threadTime[i] << " sekund\n";
            }

            if (negativeCycle())
            {
                cout << "NEGATIVE CYCLE DETECTED!\n";
                cout << "Robotu z potochnym grafom zupyneno.\n";

                hasGraph = false;
                break;
            }

            bool correct = compareResults(
                sequentialDist, sequentialNext);

            if (correct)
                cout << "Perevirka: rezultaty zbigayutsia.\n";
            else
                cout << "Perevirka: rezultaty vidrizniaiutsia!\n";

            cout << "\n========== PARALELNI REZULTATY ==========\n";

            if (choice == 3)
            {
                printAllMatrices();
            }
            else
            {
                printPath(startVertex, finishVertex);
            }
        }

        //Після операції користувач повертається до меню графа
        cout << "\nOperatsiiu zaversheno.\n";
        cout << "Vy mozhete prodovzhyty robotu z potochnym grafom.\n";
    }
}