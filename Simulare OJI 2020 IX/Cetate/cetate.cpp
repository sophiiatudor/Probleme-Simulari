#include <fstream>
#include <limits.h>

using namespace std;

ifstream fin("cetate.in");
ofstream fout("cetate.out");

long long sp[401][401];

int main()
{
    int c, n, m, k;
    fin >> c >> n >> m >> k;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            int x;
            fin >> x;
            sp[i][j] = x + sp[i - 1][j] + sp[i][j - 1] - sp[i - 1][j - 1];
        }
    }

    if (c == 1)
    {
        long long maxim = LLONG_MIN;
        int i1 = 1, j1 = 1;

        for (int i = 1; i <= n - k + 1; i++)
        {
            for (int j = 1; j <= m - k + 1; j++)
            {
                int jos = i + k - 1;
                int dreapta = j + k - 1;

                long long sum = sp[jos][dreapta] - sp[i - 1][dreapta] - sp[jos][j - 1] + sp[i - 1][j - 1];

                if (sum > maxim)
                {
                    maxim = sum;
                    i1 = i;
                    j1 = j;
                }
            }
        }

        fout << maxim << "\n" << i1 << " " << j1 << " " << i1 + k - 1 << " " << j1 + k - 1;
    }

    else
    {
        long long maxim = LLONG_MIN;
        int i1 = 1, j1 = 1, i2 = 1, j2 = 1;

        for (int sus = 1; sus <= n; sus++)
        {
            for (int jos = sus; jos <= n && jos <= sus + k - 1; jos++)
            {
                for (int stanga = 1; stanga <= m; stanga++)
                {
                    for (int dreapta = stanga; dreapta <= m && dreapta <= stanga + k - 1; dreapta++)
                    {
                        long long sum = sp[jos][dreapta] - sp[sus - 1][dreapta] - sp[jos][stanga - 1] + sp[sus - 1][stanga - 1];

                        if (sum > maxim || (sum==maxim && sus < i1 && stanga < j1 && jos < i2 && dreapta < j2))
                        {
                            maxim = sum;
                            i1 = sus;
                            j1 = stanga;
                            i2 = jos;
                            j2 = dreapta;
                        }
                    }
                }
            }
        }

        fout << maxim << '\n' << i1 << ' ' << j1 << ' ' << i2 << ' ' << j2;
    }

    return 0;
}