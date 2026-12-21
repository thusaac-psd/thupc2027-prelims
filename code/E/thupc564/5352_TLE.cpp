#include<bits/stdc++.h>
using namespace std;
int n , m , ans[100010];
int main()
{
	cin >> n;
	int N = n / 2 * 2;
	int m = N / 2 + (n & 1); int tot = 0;
	for(int i = 1 ; i < N / 2 ; i ++)
	{
		cout  << i + 1 << " " << N - i << endl;
		tot ++;
	}
	cout << "1" << " " << N / 2 << endl;
	if(N != n) cout << n << " " << n << endl;
	for(int i = 1 ; i <= m ; i ++) scanf("%1d" , &ans[i]);
	if(N != n)
	{
		if(ans[m] == 1) return printf("%d" , n) , 0;
	}
	int id = tot + 1;
	for(int i = 1 ; i <= tot ; i ++)
	{
		if(ans[i] != 1)
		{
			id = i;
			break;
		}
	}
//	id - 1 -> l , r
	int l = id , r = N - (id - 1);
//	printf("l:%d r:%d\n" , l , r);
	if(ans[tot + 1]) printf("%d" , l);
	else printf("%d" , r);
	return 0;
}