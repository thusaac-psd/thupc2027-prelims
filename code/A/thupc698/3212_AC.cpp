#include <bits/stdc++.h>
#define int long long
using namespace std;
int a[30],b[30];
void work()
{
   string s,t;
   cin >> s >> t;
   memset(a,0,sizeof(a));
   memset(b,0,sizeof(b));
   for(int i=0;i<s.size();i++)
      a[s[i]-'a'+1]++;
   for(int i=0;i<t.size();i++)
      b[t[i]-'a'+1]++;
   for(int i=1;i<=26;i++)
      if(a[i]%2!=b[i]%2){cout << 0;return;}
   cout << 1;
}
signed main()
{
	ios::sync_with_stdio(false);
   cin.tie(0);cout.tie(0);
   int T;cin >> T;
   while(T--)work();
	return 0; 
}