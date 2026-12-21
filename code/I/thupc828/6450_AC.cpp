#include <stdio.h>
int T;
long long a, b, c, d, e, f;
long long a1, b1, c1, d1, e1, f1;
bool gaosi(long long ans[4], long long a1, long long b1)
{
	long long val[3][5];
	val[1][1] = 0;
	val[1][2] = c - a;
	val[1][3] = e - a;
	val[1][4] = a1 - a;
	val[2][1] = 0;
	val[2][2] = d - b;
	val[2][3] = f - b;
	val[2][4] = b1 - b;

	if (val[2][3] * val[1][2] - val[1][3] * val[2][2] == 0)
		return false;
	if ((val[2][4] * val[1][2] - val[1][4] * val[2][2]) % (val[2][3] * val[1][2] - val[1][3] * val[2][2]))
		return false;
	ans[3] = (val[2][4] * val[1][2] - val[1][4] * val[2][2]) / (val[2][3] * val[1][2] - val[1][3] * val[2][2]);

	if (val[2][2] * val[1][3] - val[1][2] * val[2][3] == 0)
		return false;
	if ((val[2][4] * val[1][3] - val[1][4] * val[2][3]) % (val[2][2] * val[1][3] - val[1][2] * val[2][3]))
		return false;
	ans[2] = (val[2][4] * val[1][3] - val[1][4] * val[2][3]) / (val[2][2] * val[1][3] - val[1][2] * val[2][3]);

	ans[1] = 1 - ans[2] - ans[3];
	return true;
}
bool check1(long long k[4][4]) // 偶 -> 一大两小
{
	long long x = (k[1][1] ^ k[2][1] ^ k[3][1]) - 1;
	long long y = (k[1][2] ^ k[2][2] ^ k[3][2]) - 1;
	long long z = (k[1][3] ^ k[2][3] ^ k[3][3]) - 1;

	if (x + y + z != 0)
		return false;
	long long cnt = ((x - z) % 3 + 3) % 3;
	if (cnt == 0)
		return
		k[1][1] == x + 1 && k[1][2] == y && k[1][3] == z &&
		k[2][1] == x && k[2][2] == y + 1 && k[2][3] == z &&
		k[3][1] == x && k[3][2] == y && k[3][3] == z + 1;
	else if (cnt == 1)
		return
		k[1][1] == x && k[1][2] == y + 1 && k[1][3] == z &&
		k[2][1] == x && k[2][2] == y && k[2][3] == z + 1 &&
		k[3][1] == x + 1 && k[3][2] == y && k[3][3] == z;
	else
		return
		k[1][1] == x && k[1][2] == y && k[1][3] == z + 1 &&
		k[2][1] == x + 1 && k[2][2] == y && k[2][3] == z &&
		k[3][1] == x && k[3][2] == y + 1 && k[3][3] == z;
}
bool check2(long long k[4][4])
{
	for (int i = 1; i <= 3; ++i)
	{
		for (int j = 1; j <= 3; ++j)
			k[i][j] = k[1][j] + k[2][j] + k[3][j] - k[i][j] - k[i][j];
		if (check1(k))
			return true;
		for (int j = 1; j <= 3; ++j)
			k[i][j] = k[1][j] + k[2][j] + k[3][j] - k[i][j] - k[i][j];
	}
	return false;
}
int main()
{
	scanf("%d", &T);
	while (~--T)
	{
		scanf("%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &e, &f);
		scanf("%lld%lld%lld%lld%lld%lld", &a1, &b1, &c1, &d1, &e1, &f1);

		long long k[4][4];
		bool flag = true;
		if (flag)
			flag &= gaosi(k[1], a1, b1);
		if (flag)
			flag &= gaosi(k[2], c1, d1);
		if (flag)
			flag &= gaosi(k[3], e1, f1);
		if (flag)
			flag = check1(k) || check2(k);
		puts(flag ? "Yes" : "No");
	}
	return 0;
}