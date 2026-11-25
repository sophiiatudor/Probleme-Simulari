#include <fstream>

using namespace std;

ifstream fin("spiralmatrix.in");
ofstream fout("spiralmatrix.out");

int main()
{
    long long n, capat1, capat2, val = 1;
    long long x1, y1, x2, y2;
    fin >> n;

    long long sus = 1, jos = n, stanga = 1, dreapta = n;
    bool ok = true;

    capat1 = n * n / 2;
    capat2 = n * n - capat1 + 1;

    while (sus <= jos && stanga <= dreapta && ok)
    {
        for (long long i = stanga; i <= dreapta; i++)
        {
            if (val == capat1)
            {
                x1 = sus;
                y1 = i;
            }

            if (val == capat2)
            {
                x2 = sus;
                y2 = i;
                ok = false;
                break;
            }

            val++;
        }

        if (!ok) break;

        sus++;

        for (long long i = sus; i <= jos; i++)
        {
            if (val == capat1)
            {
                x1 = i;
                y1 = dreapta;
            }

            if (val == capat2)
            {
                x2 = i;
                y2 = dreapta;
                ok = false;
                break;
            }

            val++;
        }

        if (!ok) break;

        dreapta--;

        if (sus <= jos)
        {
            for (long long i = dreapta; i >= stanga; i--)
            {
                if (val == capat1)
                {
                    x1 = jos;
                    y1 = i;
                }

                if (val == capat2)
                {
                    x2 = jos;
                    y2 = i;
                    ok = false;
                    break;
                }

                val++;
            }

            if (!ok) break;

            jos--;
        }

        if (stanga <= dreapta)
        {
            for (long long i = jos; i >= sus; i--)
            {
                if (val == capat1)
                {
                    x1 = i;
                    y1 = stanga;
                }

                if (val == capat2)
                {
                    x2 = i;
                    y2 = stanga;
                    ok = false;
                    break;
                }

                val++;
            }

            stanga++;
        }
    }

    fout << x1 << ' ' << y1 << '\n' << x2 << ' ' << y2;

    return 0;
}