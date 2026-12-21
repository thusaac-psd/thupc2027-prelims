#include <bits/stdc++.h>
using namespace std;
int num1[30], num2[30];
bool solve()
{
	int cnt = 0;
	for (int i = 0; i < 26; i++)
    {
   		if (num1[i] == num2[i]) continue;
    	if (abs(num1[i] - num2[i]) & 1) return 0;
    	cnt += num1[i] - num2[i];
	}
	return cnt <= 0;
}
int main ()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
    	memset(num1, 0, sizeof(num1));
    	memset(num2, 0, sizeof(num2));
    	string a, b;
    	cin >> a >> b;
    	for (int i = 0; i < a.size(); i++) num1[a[i] - 'a']++;
    	for (int i = 0; i < b.size(); i++) num2[b[i] - 'a']++;
    	if (solve()) cout << 1;
    	else cout << 0; 
	}
    return 0;
}