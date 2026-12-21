#include<cstdio>
using namespace std;
long long t;
long long x1[3], y1[3], x2[3], y2[3], ka[3], kb[3], sum;
bool check(){
	for(int i = 0; i < 3; i++){
		long long xa = x1[(i + 1) % 3] - x1[i], ya = y1[(i + 1) % 3] - y1[i];
		long long xb = x1[(i + 2) % 3] - x1[i], yb = y1[(i + 2) % 3] - y1[i];
		long long xc = x2[i] - x1[i], yc = y2[i] - y1[i];
		//printf("%lld %lld %lld %lld %lld %lld\n", xa, ya, xb, yb, xc, yc);
		if((xc * ya - xa * yc) % (xb * ya - xa * yb) != 0) return 0;
		if((xc * yb - xb * yc) % (xa * yb - xb * ya) != 0) return 0;
		long long l1 = (xc * ya - xa * yc) / (xb * ya - xa * yb);
		long long l2 = (xc * yb - xb * yc) / (xa * yb - xb * ya);
		//printf("%lld %lld\n", l1, l2); //sum1 += l1, sum2 += l2;
		if((l2 - l1) % 3 != 0) return 0; sum += l2 - l1;
	} return (sum <= 3 && sum >= -3);
} long long abs(long long x){
	return((x > 0) ? x : -x);
}
int main(){
	//freopen("input.in", "r", stdin), freopen("output.out", "w", stdout);
	scanf("%lld", &t);
	while(t--){
		scanf("%lld%lld%lld%lld%lld%lld", &x1[0], &y1[0], &x1[1], &y1[1], &x1[2], &y1[2]);
		scanf("%lld%lld%lld%lld%lld%lld", &x2[0], &y2[0], &x2[1], &y2[1], &x2[2], &y2[2]);
		ka[0] = x1[0] - x1[1], ka[1] = x1[1] - x1[2], ka[2] = x1[2] - x1[0];
		kb[0] = y1[0] - y1[1], kb[1] = y1[1] - y1[2], kb[2] = y1[2] - y1[0];
		bool fl = 0;
		for(int i = 0; i < 3; i++){
			//printf("%lld %lld %lld %lld %lld %lld\n", ka[0], kb[0], ka[1], kb[1], ka[2], kb[2]);
			//printf("%lld %lld\n", x2[i] - x2[(i+1)%3], y2[i] - y2[(i+1)%3]);
			if(abs(x2[i] - x2[(i+1)%3]) == abs(ka[0]) && abs(y2[i] - y2[(i+1)%3]) == abs(kb[0]) && 
			(x2[i] - x2[(i+1)%3]) * (y2[i] - y2[(i+1)%3]) == ka[0] * kb[0]) continue;
			if(abs(x2[i] - x2[(i+1)%3]) == abs(ka[1]) && abs(y2[i] - y2[(i+1)%3]) == abs(kb[1]) && 
			(x2[i] - x2[(i+1)%3]) * (y2[i] - y2[(i+1)%3]) == ka[1] * kb[1]) continue;
			if(abs(x2[i] - x2[(i+1)%3]) == abs(ka[2]) && abs(y2[i] - y2[(i+1)%3]) == abs(kb[2]) && 
			(x2[i] - x2[(i+1)%3]) * (y2[i] - y2[(i+1)%3]) == ka[2] * kb[2]) continue;
			printf("No\n"); fl = 1; break;
		} if(fl) continue;
		printf("%s", (check() ? "Yes\n" : "No\n")); sum = 0; 
	} return 0;
}