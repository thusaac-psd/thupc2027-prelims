#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;
int T,n,k,a[2000005],b[200005],x,y,x2,y2,x3,y3,cnt;
int x4,x5,x6,y4,y5,y6;
string s,t;
void sf()
{
	//cout << "---: " << x4 << " " << y4 << " " << x5 << " " << y5 << " " << x6 << " " << y6 << " :---- " << " ----:" << x << " " << y << " " << x2 << " " << y2 << " " << x3 << " " << y3 << ":---- ";
	int ju1 = x4 - x,ju2 = x5 - x2,ju3 = x6 - x3;
	int j1 = y4 - y,j2 = y5 - y2,j3 = y6 - y3;
	if(ju1 == ju2 && ju2 == ju3 && j1 == j2 && j2 == j3 && 
	((x2 - x == 0 && x == x4) || (x2 != x && ju1 % (x2 - x) == 0 && (ju1 / (x2 - x) % 3 + 3) % 3 == 0)) 
	&& ((y2 - y == 0 && y == y4) || (y2 != y && j1 % (y2 - y) == 0 && (j1 / (y2 - y) % 3 + 3) % 3 == 0)))cnt ++;
//	cout << "Note: " << cnt << " ";
	ju1 = x5 - x,ju2 = x6 - x2,ju3 = x4 - x3;
	j1 = y5 - y,j2 = y6 - y2,j3 = y4 - y3;
	if(ju1 == ju2 && ju2 == ju3 && j1 == j2 && j2 == j3 && 
	((x2 - x == 0 && x == x4) || (x2 != x && ju1 % (x2 - x) == 0 && (ju1 / (x2 - x) % 3 + 3) % 3 == 0)) 
	&& ((y2 - y == 0 && y == y4) || (y2 != y && j1 % (y2 - y) == 0 && (j1 / (y2 - y) % 3 + 3) % 3 == 0)))cnt ++;
//	cout << cnt << " ";
	ju1 = x6 - x,ju2 = x4 - x2,ju3 = x5 - x3;
	j1 = y6 - y,j2 = y4 - y2,j3 = y5 - y3;
	if(ju1 == ju2 && ju2 == ju3 && j1 == j2 && j2 == j3 && 
	((x2 - x == 0 && x == x4) || (x2 != x && ju1 % (x2 - x) == 0 && (ju1 / (x2 - x) % 3 + 3) % 3 == 0)) 
	&& ((y2 - y == 0 && y == y4) || (y2 != y && j1 % (y2 - y) == 0 && (j1 / (y2 - y) % 3 + 3) % 3 == 0)))cnt ++;
//	cout << cnt << " ";
	x4 = x5 + x6 - x4,y4 = y5 + y6 - y4;
	ju1 = x4 - x,ju2 = x5 - x2,ju3 = x6 - x3;
	j1 = y4 - y,j2 = y5 - y2,j3 = y6 - y3;
	if(ju1 == ju2 && ju2 == ju3 && j1 == j2 && j2 == j3 && 
	((x2 - x == 0 && x == x4) || (x2 != x && ju1 % (x2 - x) == 0 && (ju1 / (x2 - x) % 3 + 3) % 3 == 0)) 
	&& ((y2 - y == 0 && y == y4) || (y2 != y && j1 % (y2 - y) == 0 && (j1 / (y2 - y) % 3 + 3) % 3 == 0)))cnt ++;
	//	cout << cnt << " ";
	ju1 = x5 - x,ju2 = x6 - x2,ju3 = x4 - x3;
	j1 = y5 - y,j2 = y6 - y2,j3 = y4 - y3;
	if(ju1 == ju2 && ju2 == ju3 && j1 == j2 && j2 == j3 && 
	((x2 - x == 0 && x == x4) || (x2 != x && ju1 % (x2 - x) == 0 && (ju1 / (x2 - x) % 3 + 3) % 3 == 0)) 
	&& ((y2 - y == 0 && y == y4) || (y2 != y && j1 % (y2 - y) == 0 && (j1 / (y2 - y) % 3 + 3) % 3 == 0)))cnt ++;
	//	cout << cnt << " ";
	ju1 = x6 - x,ju2 = x4 - x2,ju3 = x5 - x3;
	j1 = y6 - y,j2 = y4 - y2,j3 = y5 - y3;
	if(ju1 == ju2 && ju2 == ju3 && j1 == j2 && j2 == j3 && 
	((x2 - x == 0 && x == x4) || (x2 != x && ju1 % (x2 - x) == 0 && (ju1 / (x2 - x) % 3 + 3) % 3 == 0)) 
	&& ((y2 - y == 0 && y == y4) || (y2 != y && j1 % (y2 - y) == 0 && (j1 / (y2 - y) % 3 + 3) % 3 == 0)))cnt ++;
	//	cout << cnt << "\n";
}
void solve()
{
	cin >> x4 >> y4 >> x5 >> y5 >> x6 >> y6;
	cin >> x >> y >> x2 >> y2 >> x3 >> y3;
	cnt = 0;
	sf();
	//cout << cnt << '\n';
	x5 = x4 + x6 - x5,y5 = y4 + y6 - y5;
	x6 = x4 + x5 - x6,y6 = y4 + y5 - y6;
	x5 = x4 + x6 - x5,y5 = y4 + y6 - y5;
	//cout << x4 << " " << y4 << " " <<x5 << " " << y5 << " " << x6 << " " << y6 << '\n';
	sf();
//	cout << cnt << '\n';
	x5 = x4 + x6 - x5,y5 = y4 + y6 - y5;
	x6 = x4 + x5 - x6,y6 = y4 + y5 - y6;
	x5 = x4 + x6 - x5,y5 = y4 + y6 - y5;
	//	cout << x4 << " " << y4 << " " <<x5 << " " << y5 << " " << x6 << " " << y6 << '\n';
	sf();
//	cout << cnt << '\n';
	if(cnt)cout << "Yes\n";
	else cout << "No\n";
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> T;// T = 1;
	while(T --)solve();
}