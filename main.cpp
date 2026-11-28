#include <iostream>
#include <random>
#include <chrono>
#include <utility>
#include <cmath>

using namespace std;
using namespace chrono;

void printArray(const int a[], int n)
{
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;
}

void copyArray(const int a[], int b[], int n)
{
    for (int i = 0; i < n; i++)
        b[i] = a[i];
}

void bubbleSort(int a[], int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1])
                swap(a[j], a[j + 1]);
}

void insertionSort(int a[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int x = a[i];
        int j = i - 1;

        while (j >= 0 && a[j] > x)
        {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = x;
    }
}

void selectionSort(int a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int k = i;

        for (int j = i + 1; j < n; j++)
            if (a[j] < a[k])
                k = j;

        swap(a[i], a[k]);
    }
}

void gnomeSort(int a[], int n)
{
    int i = 1;

    while (i < n)
    {
        if (i == 0 || a[i] >= a[i - 1])
            i++;
        else
        {
            swap(a[i], a[i - 1]);
            i--;
        }
    }
}

void quickSort(int a[], int left, int right)
{
    int i = left;
    int j = right;
    int middle = a[(left + right) / 2];

    while (i <= j)
    {
        while (a[i] < middle)
            i++;
        while (a[j] > middle)
            j--;

        if (i <= j)
        {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }

    if (left < j)
        quickSort(a, left, j);
    if (i < right)
        quickSort(a, i, right);
}

void findMinMax(const int a[], int n, int &mn, int &mx)
{
    mn = a[0];
    mx = a[0];

    for (int i = 1; i < n; i++)
    {
        if (a[i] < mn)
            mn = a[i];

        if (a[i] > mx)
            mx = a[i];
    }
}

int linearSearch(const int a[], int n, int x)
{
    for (int i = 0; i < n; i++)
        if (a[i] == x)
            return i;

    return -1;
}

int binarySearch(const int a[], int n, int x)
{
    int left = 0;
    int right = n - 1;

    while (left <= right)
    {
        int mid = (left + right) / 2;

        if (a[mid] == x)
            return mid;

        if (a[mid] < x)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

int lowerBorder(const int a[], int n, int x)
{
    int left = 0;
    int right = n;

    while (left < right)
    {
        int mid = (left + right) / 2;

        if (a[mid] < x)
            left = mid + 1;
        else
            right = mid;
    }

    return left;
}

int upperBorder(const int a[], int n, int x)
{
    int left = 0;
    int right = n;

    while (left < right)
    {
        int mid = (left + right) / 2;

        if (a[mid] <= x)
            left = mid + 1;
        else
            right = mid;
    }

    return left;
}

int main()
{
    const int N = 100;
    const int R = 1000;

    int a[N];
    int b[N];
    int choice;

    mt19937 gen(random_device{}());
    uniform_int_distribution<int> d(-99, 99);

    for (int i = 0; i < N; i++)
        a[i] = d(gen);

    do
    {
        cout << "\n1. Random array";
        cout << "\n2. Manual input";
        cout << "\n3. Print array";
        cout << "\n4. Sorting";
        cout << "\n5. Min and max";
        cout << "\n6. Average and indexes";
        cout << "\n7. Less than a, greater than b";
        cout << "\n8. Binary and linear search";
        cout << "\n9. Swap elements";
        cout << "\n10. Individual task";
        cout << "\n0. Exit";
        cout << "\nChoose: ";
        if (!(cin >> choice))
            return 0;

        switch (choice)
        {
        case 1:
        {
            for (int i = 0; i < N; i++)
                a[i] = d(gen);

            printArray(a, N);
            break;
        }

        case 2:
        {
            cout << "Enter 100 numbers:\n";

            for (int i = 0; i < N; i++)
                if (!(cin >> a[i]))
                    return 0;

            break;
        }

        case 3:
        {
            printArray(a, N);
            break;
        }

        case 4:
        {
            for (int k = 1; k <= 5; k++)
            {
                double total = 0;

                for (int r = 0; r < R; r++)
                {
                    copyArray(a, b, N);

                    auto start = steady_clock::now();

                    if (k == 1)
                        bubbleSort(b, N);
                    if (k == 2)
                        insertionSort(b, N);
                    if (k == 3)
                        selectionSort(b, N);
                    if (k == 4)
                        gnomeSort(b, N);
                    if (k == 5)
                        quickSort(b, 0, N - 1);

                    auto finish = steady_clock::now();

                    total += duration<double, micro>(
                        finish - start).count();
                }

                if (k == 1)
                    cout << "\nBubble sort: ";
                if (k == 2)
                    cout << "\nInsertion sort: ";
                if (k == 3)
                    cout << "\nSelection sort: ";
                if (k == 4)
                    cout << "\nGnome sort: ";
                if (k == 5)
                    cout << "\nQuick sort: ";

                cout << total / R << " us\n";
                printArray(b, N);
            }

            break;
        }

        case 5:
        {
            int mn, mx;

            auto start = steady_clock::now();

            for (int r = 0; r < R; r++)
                findMinMax(a, N, mn, mx);

            auto finish = steady_clock::now();

            cout << "Unsorted array:\n";
            cout << "Min: " << mn << endl;
            cout << "Max: " << mx << endl;
            cout << "Time: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            copyArray(a, b, N);
            quickSort(b, 0, N - 1);

            start = steady_clock::now();

            for (int r = 0; r < R; r++)
            {
                mn = b[0];
                mx = b[N - 1];
            }

            finish = steady_clock::now();

            cout << "Sorted array:\n";
            cout << "Min: " << mn << endl;
            cout << "Max: " << mx << endl;
            cout << "Time: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            break;
        }

        case 6:
        {
            int mn, mx;
            int indexes[N];
            int count = 0;

            findMinMax(a, N, mn, mx);

            int avg = (int)round(((double)mn + mx) / 2);

            cout << "Average: " << avg << endl;

            auto start = steady_clock::now();

            for (int r = 0; r < R; r++)
            {
                count = 0;
                for (int i = 0; i < N; i++)
                {
                    if (a[i] == avg)
                    {
                        indexes[count] = i;
                        count++;
                    }
                }
            }

            auto finish = steady_clock::now();

            cout << "Unsorted indexes: ";

            for (int i = 0; i < count; i++)
                cout << indexes[i] << " ";

            cout << "\nCount: " << count << endl;
            cout << "Time: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            copyArray(a, b, N);
            quickSort(b, 0, N - 1);

            int left, right;
            start = steady_clock::now();

            for (int r = 0; r < R; r++)
            {
                left = lowerBorder(b, N, avg);
                right = upperBorder(b, N, avg);
            }

            finish = steady_clock::now();

            cout << "Sorted indexes: ";

            for (int i = left; i < right; i++)
                cout << i << " ";

            cout << "\nCount: " << right - left << endl;
            cout << "Time: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            break;
        }

        case 7:
        {
            int x, y;

            cout << "Enter a and b: ";
            if (!(cin >> x >> y))
                return 0;

            copyArray(a, b, N);
            quickSort(b, 0, N - 1);

            int less, greater;
            auto start = steady_clock::now();

            for (int r = 0; r < R; r++)
            {
                less = lowerBorder(b, N, x);
                greater = N - upperBorder(b, N, y);
            }

            auto finish = steady_clock::now();

            cout << "Binary counting:\n";
            cout << "Less: " << less << endl;
            cout << "Greater: " << greater << endl;
            cout << "Time: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            less = 0;
            greater = 0;

            start = steady_clock::now();

            for (int r = 0; r < R; r++)
            {
                less = 0;
                greater = 0;
                for (int i = 0; i < N; i++)
                {
                    if (b[i] < x)
                        less++;
                    if (b[i] > y)
                        greater++;
                }
            }

            finish = steady_clock::now();

            cout << "Linear counting:\n";
            cout << "Less: " << less << endl;
            cout << "Greater: " << greater << endl;
            cout << "Time: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            break;
        }

        case 8:
        {
            int x;
            volatile int result1 = -1;
            volatile int result2 = -1;

            cout << "Enter number: ";
            if (!(cin >> x))
                return 0;

            copyArray(a, b, N);
            quickSort(b, 0, N - 1);

            auto start = steady_clock::now();

            for (int i = 0; i < R; i++)
                result1 = linearSearch(b, N, x);

            auto finish = steady_clock::now();

            cout << "Linear search: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            start = steady_clock::now();

            for (int i = 0; i < R; i++)
                result2 = binarySearch(b, N, x);

            finish = steady_clock::now();

            cout << "Binary search: "
                 << duration<double, micro>(
                     finish - start).count() / R
                 << " us\n";

            if (result1 != -1)
                cout << "Linear index: " << result1 << endl;
            else
                cout << "Linear: not found\n";

            if (result2 != -1)
                cout << "Binary index: " << result2 << endl;
            else
                cout << "Binary: not found\n";

            break;
        }

        case 9:
        {
            int i, j;

            cout << "Enter two indexes: ";
            if (!(cin >> i >> j))
                return 0;

            if (i < 0 || i >= N || j < 0 || j >= N)
            {
                cout << "Wrong indexes\n";
                break;
            }

            volatile int exchange[N];
            const int swaps = 100001;

            for (int k = 0; k < N; k++)
                exchange[k] = a[k];

            auto start = steady_clock::now();

            for (int k = 0; k < swaps; k++)
            {
                int temp = exchange[i];
                exchange[i] = exchange[j];
                exchange[j] = temp;
            }

            auto finish = steady_clock::now();

            a[i] = exchange[i];
            a[j] = exchange[j];

            cout << "Time: "
                 << duration<double, micro>(
                     finish - start).count() / swaps
                 << " us\n";

            printArray(a, N);
            break;
        }

        case 10:
        {
            int count = 0;

            copyArray(a, b, N);

            cout << "Original array:\n";
            printArray(b, N);

            for (int i = 0; i < N; i++)
            {
                if (b[i] % 3 == 0)
                {
                    b[i] = 0;
                    count++;
                }
            }

            cout << "New array:\n";
            printArray(b, N);
            cout << "Count: " << count << endl;

            break;
        }

        case 0:
            break;

        default:
            cout << "Wrong choice\n";
        }

    } while (choice != 0);

    return 0;
}

