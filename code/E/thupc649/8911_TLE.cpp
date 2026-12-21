#include <iostream>
#include <unistd.h>

using namespace std;

int n;
bool fnd = false;
string status;

signed main()
{
    cin >> n;
    cout << (n + 1) / 2 << endl;
    cout.flush();
    int len = n / 2;
    for (int i = 1; i + len <= n; i++)
        cout << i << ' ' << i + len - 1 << endl;
    cout.flush();
    cin >> status;
    sleep(10000);
    status = ' ' + status;
    if (status[1] == '0')
    {
        for (int i = 2; i <= (n + 1) / 2; i++)
            if (status[i] == '1')
            {
                cout << i + len - 1 << endl;
                cout.flush();
                return 0;
            }
        cout << n << endl;
        cout.flush();
    }
    else
    {
        for (int i = 2; i <= (n + 1) / 2; i++)
            if (status[i] == '0')
            {
                cout << i - 1 << endl;
                cout.flush();
                return 0;
            }
        cout << n << endl;
        cout.flush();
    }
    return 0;
}