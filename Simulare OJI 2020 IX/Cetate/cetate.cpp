#include <fstream>
#include <limits.h>
#include <deque>
#include <utility>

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

        fout << maxim << '\n' << i1 << ' ' << j1 << ' ' << i1 + k - 1 << ' ' << j1 + k - 1 << '\n';
    }

    else
    {
        long long maxim = LLONG_MIN;
        long long s[401], p[401];
        pair<pair<int, int>, pair<int, int>> rasp;

        for (int i1 = 1; i1 <= n; i1++)
        {
            for (int i2 = i1; i2 <= n && i2 - i1 + 1 <= k; i2++)
            {
                for (int j = 1; j <= m; j++)
                {
                    s[j] = sp[i2][j] - sp[i1 - 1][j] - sp[i2][j - 1] + sp[i1 - 1][j - 1];
                }

                p[0] = 0;
                for (int j = 1; j <= m; j++) p[j] = p[j - 1] + s[j];
                deque<int> stk;

                for (int dr = 1; dr <= m; dr++)
                {
                    int nou = dr - 1;

                    while (!stk.empty() && p[nou] < p[stk.back()]) stk.pop_back();
                    stk.push_back(nou);

                    if (stk.front() < dr - k) stk.pop_front();

                    int st = stk.front() + 1;
                    long long sum = p[dr] - p[stk.front()];

                    pair<pair<int, int>, pair<int, int>> config = { {i1, st}, {i2, dr} };

                    if (sum > maxim || (sum == maxim && config < rasp))
                    {
                        maxim = sum;
                        rasp = config;
                    }
                }
            }
        }

        fout << maxim << '\n' << rasp.first.first << ' ' << rasp.first.second << ' ' << rasp.second.first << ' ' << rasp.second.second << '\n';
    }

    return 0;
}