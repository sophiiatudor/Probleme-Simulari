#include <fstream>

using namespace std;

ifstream fin("spiralmatrix.in");
ofstream fout("spiralmatrix.out");

void afiseazaPozitia(long long n, long long p)
{
    long long st = 0, dr = (n - 1) / 2;

    while (st < dr)
    {
        long long inel = (st + dr + 1) / 2;
        long long latura = n - 2 * inel;
        long long primul = n * n - latura * latura + 1;

        if (primul <= p) st = inel;
        else dr = inel - 1;
    }

    long long latura = n - 2 * st;
    long long sus = st + 1, stanga = st + 1;
    long long d = latura - 1;
    long long pasi = p - (n * n - latura * latura + 1);

    if (pasi <= d) fout << sus << ' ' << stanga + pasi << '\n';
    else if (pasi <= 2 * d) fout << sus + (pasi - d) << ' ' << stanga + d << '\n';
    else if (pasi <= 3 * d) fout << sus + d << ' ' << stanga + d - (pasi - 2 * d) << '\n';
    else fout << sus + d - (pasi - 3 * d) << ' ' << stanga << '\n';
}

int main()
{
    long long n;
    fin >> n;

    long long total = n * n;
    long long capat1 = total / 2;
    long long capat2 = total - capat1 + 1;

    afiseazaPozitia(n, capat1);
    afiseazaPozitia(n, capat2);
}