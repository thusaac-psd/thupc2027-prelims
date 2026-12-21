#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef array<ll, 2> pii;

pair<bool, i128> chk(pii A, pii B, pii C)
{
	i128 u = (i128)A[1] * B[0] - (i128)A[0] * B[1];
	i128 v = (i128)A[1] * C[0] - (i128)A[0] * C[1];
	i128 p, q;
	p = (u < 0) ? -u : u;
	q = (v < 0) ? -v : v;
	if(!(u != 0 && q % p == 0))
		return make_pair(0, 0);
	return make_pair(1, v / u);
}
pii df(pii A, pii B)
{
	return {A[0] - B[0], A[1] - B[1]};
}
bool wrk(array<pii, 3> A, array<pii, 3> B)
{
	int i, j;
	for(i = 0; i < 3; i++)
	{
		if(df(A[1], A[0]) != df(B[(i + 1) % 3], B[i % 3]) || df(A[2], A[0]) != df(B[(i + 2) % 3], B[i % 3]))
			continue;
		auto x = chk(df(A[1], A[0]), df(A[2], A[0]), df(B[i % 3], A[0]));
		auto y = chk(df(A[2], A[0]), df(A[1], A[0]), df(B[i % 3], A[0]));
		if(!x.first || !y.first)
			continue;
		if(((y.second % 3 - x.second % 3) % 3 + 3) % 3 == i)
			return 1;
	}
	return 0;
}
bool work(array<pii, 3> A, array<pii, 3> B)
{
	if(wrk(A, B))
		return 1;
	A[0] = {A[1][0] + A[2][0] - A[0][0], A[1][1] + A[2][1] - A[0][1]};
	return wrk(A, B);
}
void solve()
{
	int i, j;
	array<pii, 3> A, B;
	for(i = 0; i < 3; i++)
		for(j = 0; j < 2; j++)
			scanf("%lld", &A[i][j]);
	for(i = 0; i < 3; i++)
		for(j = 0; j < 2; j++)
			scanf("%lld", &B[i][j]);
	printf(work(A, B) ? "Yes\n" : "No\n");
}

int main()
{
	int t;
	scanf("%d", &t);
	while(t--)
		solve();
	return 0;
}