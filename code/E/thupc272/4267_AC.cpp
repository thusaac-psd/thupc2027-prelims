// 全身全霊！MORE MORE JUMP!!
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
const int N = 100005;
int n, ans;char a[N];
int main(){scanf("%d", &n);
	printf("%d\n", (n += n & 1) >> 1), fflush(stdout);
	for (int i = 1;i <= n >> 1;i ++)
	printf("%d %d\n", i, i + n / 2 - 1), fflush(stdout);
	scanf("%s", a + 1);int c = 0;
	for (int i = 1;i <= n >> 1;i ++) c += a[i] - '0';
	if (c == 0) ans = n;
	else if (a[1] - '0') ans = c;
	else ans = n - c;
	printf("%d\n", ans), fflush(stdout);
}