#include <iostream>
using namespace std;
typedef long long ll;
int n;
string s;
int main()
{
	cin >> n;
	cout << n << endl;
	for (int i = 1; i <= n; i++)
		cout << i << " " << i << endl;
	cin >> s;
	for (int i = 1; i <= n; i++)
		if (s[i - 1] == '1')
			cout << i << endl;
	return 0;
}