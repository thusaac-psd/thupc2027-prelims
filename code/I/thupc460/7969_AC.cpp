#include <cstdio>
#include <cassert>
#include <algorithm>

using namespace std;

int main()
{
	// freopen("I.in", "r", stdin);
	int t;
	scanf("%d", &t);
	while(t--)
	{
		long long x1, y1, x2, y2, x3, y3;
		long long u1, v1, u2, v2, u3, v3;
		scanf("%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld", &x1, &y1, &x2, &y2, &x3, &y3, &u1, &v1, &u2, &v2, &u3, &v3);
		{
			long long px1 = x1, px2 = x2, px3 = x3, py1 = y1, py2 = y2, py3 = y3;
			long long pu1 = u1, pu2 = u2, pu3 = u3, pv1 = v1, pv2 = v2, pv3 = v3; // pvz!
			if(px2 < px3 || px2 == px3 && py2 < py3) { swap(px2, px3); swap(py2, py3); }
			if(px1 < px2 || px1 == px2 && py1 < py2) { swap(px1, px2); swap(py1, py2); }
			if(px2 < px3 || px2 == px3 && py2 < py3) { swap(px2, px3); swap(py2, py3); }
			if(pu2 < pu3 || pu2 == pu3 && pv2 < pv3) { swap(pu2, pu3); swap(pv2, pv3); }
			if(pu1 < pu2 || pu1 == pu2 && pv1 < pv2) { swap(pu1, pu2); swap(pv1, pv2); }
			if(pu2 < pu3 || pu2 == pu3 && pv2 < pv3) { swap(pu2, pu3); swap(pv2, pv3); }
			if(px1 - px2 != pu1 - pu2 || py1 - py2 != pv1 - pv2 || px2 - px3 != pu2 - pu3 || py2 - py3 != pv2 - pv3)
			{
				u1 = u2 + u3 - u1;
				v1 = v2 + v3 - v1;
			}
		}
		long long dx, dy;
		{
			long long px1 = x1, px2 = x2, px3 = x3, py1 = y1, py2 = y2, py3 = y3;
			long long pu1 = u1, pu2 = u2, pu3 = u3, pv1 = v1, pv2 = v2, pv3 = v3; // pvz!
			if(px2 < px3 || px2 == px3 && py2 < py3) { swap(px2, px3); swap(py2, py3); }
			if(px1 < px2 || px1 == px2 && py1 < py2) { swap(px1, px2); swap(py1, py2); }
			if(px2 < px3 || px2 == px3 && py2 < py3) { swap(px2, px3); swap(py2, py3); }
			if(pu2 < pu3 || pu2 == pu3 && pv2 < pv3) { swap(pu2, pu3); swap(pv2, pv3); }
			if(pu1 < pu2 || pu1 == pu2 && pv1 < pv2) { swap(pu1, pu2); swap(pv1, pv2); }
			if(pu2 < pu3 || pu2 == pu3 && pv2 < pv3) { swap(pu2, pu3); swap(pv2, pv3); }
			if(px1 - px2 != pu1 - pu2 || py1 - py2 != pv1 - pv2 || px2 - px3 != pu2 - pu3 || py2 - py3 != pv2 - pv3)
			{
				printf("No\n");
				continue;
			}
			dx = pu1 - px1; dy = pv1 - py1;
		}
		/*
		a(p1.x-p3.x) + b(p2.x-p3.x) = delta.x
		a(p1.y-p3.y) + b(p2.y-p3.y) = delta.y
		*/
		long long ap = dx * (y2 - y3) - dy * (x2 - x3), aq = (x1 - x3) * (y2 - y3) - (x2 - x3) * (y1 - y3);
		long long bp = (x1 - x3) * dy - dx * (y1 - y3), bq = aq;
		if(aq == 0)
		{
			if(ap == 0 && bp == 0) printf("Yes\n");
			else printf("No\n");
			continue;
		}
		if(ap % aq || bp % bq)
		{
			printf("No\n");
			continue;
		}
		long long a = ap / aq, b = bp / bq;
		long long rx1 = x1 + a * (x1 - x3) + b * (x2 - x3), ry1 = y1 + a * (y1 - y3) + b * (y2 - y3);
		long long rx2 = x2 + a * (x1 - x3) + b * (x2 - x3), ry2 = y2 + a * (y1 - y3) + b * (y2 - y3);
		long long rx3 = x3 + a * (x1 - x3) + b * (x2 - x3), ry3 = y3 + a * (y1 - y3) + b * (y2 - y3);
		int id1 = (rx1 == u1 && ry1 == v1 ? 1 : (rx2 == u1 && ry2 == v1 ? 2 : (rx3 == u1 && ry3 == v1 ? 3 : -1)));
		int id2 = (rx1 == u2 && ry1 == v2 ? 1 : (rx2 == u2 && ry2 == v2 ? 2 : (rx3 == u2 && ry3 == v2 ? 3 : -1)));
		int id3 = (rx1 == u3 && ry1 == v3 ? 1 : (rx2 == u3 && ry2 == v3 ? 2 : (rx3 == u3 && ry3 == v3 ? 3 : -1)));
		assert(id1 != -1 && id2 != -1 && id3 != -1);
		int iddt = id3 % 3;
		if(id1 != iddt % 3 + 1 || id2 != (iddt + 1) % 3 + 1 || iddt != ((2 * a + b) % 3 + 3) % 3)
		{
			printf("No\n");
			continue;
		}
		printf("Yes\n");
	}
	return 0;
}