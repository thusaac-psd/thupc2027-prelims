#include<bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    string s = "";
    cin >> t;
    while(t--)
    {
        string a,b;
        cin >> a >> b;
        if(a.size() % 2 != b.size() % 2) s += '0';
        else
        {
            int cnta[30],cntb[30];
            for(int i = 0; i < 26; i++)
            {
                cnta[i] = cntb[i] = 0;
            }
            for(int i = 0; i <= a.size() - 1; i++)
            {
                cnta[a[i] - 'a']++;
            }
            for(int i = 0; i <= b.size() - 1; i++)
            {
                cntb[b[i] - 'a']++;
            }
            bool f = 0;
            for(int i = 0; i < 26; i++)
            {
                if(cnta[i] % 2 != cntb[i] % 2)
                {
                    s += '0';
                    f = 1;
                    break;
                }
            }
            if(!f) s += '1';
        }
    }
    cout << s << endl;
    return 0;
}