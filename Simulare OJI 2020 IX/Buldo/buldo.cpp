#include <fstream>
#include <limits.h>

using namespace std;

ifstream fin("buldo.in");
ofstream fout("buldo.out");

int n, st = INT_MAX, dr = INT_MIN, H;
long long C;
int h[100001];

int main()
{
    fin >> n;
    for (int i = 1; i <= n; i++)
    {
        fin >> h[i];

        if (h[i] > dr)
            dr = h[i];
        if (h[i] < st)
            st = h[i];
    }

    while (st < dr)
    {
        H = st + (dr - st + 1) / 2;
        C = 0;
        for (int i = 1; i <= n; i++)
        {
            C += h[i] - H;
            if (C < 0) break;
        }

        if (C >= 0) st = H;
        else dr = H - 1;
    }

    fout << st;
    return 0;
}