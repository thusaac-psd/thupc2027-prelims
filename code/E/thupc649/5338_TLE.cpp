#include <iostream>

using namespace std;

int n;
bool status[100000], fnd = false;

signed main()
{
    cin >> n;
    cout << (n + 1) / 2 << endl;
    cout.flush();
    int len = n / 2;
    for (int i = 1; i + len < n; i++)
    {
        cout << i << ' ' << i + len - 1 << endl;
        cout.flush();
    }
    for (int i = 1; i <= (n + 1) / 2; i++)
    {
        cin >> status[i];
        if (status[i])
        {
            if (!fnd)
                fnd == true;
        }
        else if (fnd){
            cout << i - 1;
            break;
        }
    }
    if (!fnd)
        cout << n;
    else cout << n-1;
    cout.flush();
    return 0;
}