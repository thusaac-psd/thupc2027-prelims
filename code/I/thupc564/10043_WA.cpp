#include<bits/stdc++.h>
#define int long long 
#define i128 __int128
using namespace std;
struct node
{
	int x , y;
	node operator + (const node &qwq) const
	{
		return (node){x + qwq.x , y + qwq.y};
	}
	node operator - (const node &qwq) const
	{
		return (node){x - qwq.x , y - qwq.y};
	}
	node operator * (const int &qwq) const
	{
		return (node){x * qwq , y * qwq};
	}
	bool operator == (const node &qwq) const
	{
		return (x == qwq.x && y == qwq.y);
	}
};
struct Node
{
	node g1 , g2;
	bool operator == (const Node &qwq) const
	{
		return g1 == qwq.g1 && g2 == qwq.g2;
	}
};
void solve()
{
	node p1 , p2 , p3; scanf("%lld%lld%lld%lld%lld%lld" , &p1.x , &p1.y , &p2.x , &p2.y , &p3.x , &p3.y);
	node q1 , q2 , q3; scanf("%lld%lld%lld%lld%lld%lld" , &q1.x , &q1.y , &q2.x , &q2.y , &q3.x , &q3.y);
	node u = p2 - p1 , v = p3 - p1;
	node U = q2 - q1 , V = q3 - q1;
	vector<pair<Node , bool>> vec;
	vec.push_back(make_pair((Node){u , v} , false));
	vec.push_back(make_pair((Node){v * -1 , u * -1} , true));
	vec.push_back(make_pair((Node){v - u , v} , false));
	vec.push_back(make_pair((Node){u , v - u} , false));
	vec.push_back(make_pair((Node){v - u , u * -1} , true));
	vec.push_back(make_pair((Node){v * -1 , u - v} , true));
	for(auto it : vec)
	{
		if(not (it.first == (Node){U , V})) continue;
		node d = (node){0 , 0};
		if(it.second) d = u + v;
		node w = q1 - p1 - d;
		i128 K = (i128)u.x * v.y - (i128)u.y * v.x;
		i128 num1 = (i128)w.x * v.y -(i128) w.y * v.x;
		i128 num2 = (i128)w.y * u.x - (i128)w.x * u.y;
		if(num1 % K != 0) continue;
		if(num2 % K != 0) continue;
		i128 A = num1 / K , B = num2 / K;
		if((A % 3 + 3) % 3 != (B % 3 + 3) % 3) continue;
		puts("Yes");
		return void();
	}
	puts("No");
}
signed main()
{
	int T; scanf("%lld" , &T);
	while(T --) solve(); 
	return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
*/