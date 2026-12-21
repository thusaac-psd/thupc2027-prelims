#include <iostream>
#include <utility>
#include <vector>
#include <algorithm>
#include<cassert>
using namespace std;
using i128 =  __int128_t;
using point = pair<long long,long long>;

bool corss_product(vector<point> & vec)
{
    i128 i = -(vec[1].first * vec[2].second - vec[1].second * vec[2].first);
    i128 j = vec[0].first * vec[2].second - vec[0].second * vec[1].first;
    i128 k = vec[0].first * vec[1].second - vec[0].second * vec[1].first;

    
    if((i % k != 0) || (i % k != 0))
        return false;

    return (( - i / k + j / k) % 3) == 0;
}


bool arcable(point & p1,point & p2,point & p3,point & q1,point & q2,point & q3)
{
    //cout << "entered";
    vector<point> subbed_p;
    vector<point> subbed_q;

    subbed_p.push_back({p1.first - p2.first,p1.second - p2.second});
    subbed_p.push_back({p2.first - p3.first,p2.second - p3.second});
    subbed_p.push_back({p3.first - p1.first,p3.second - p1.second});

    subbed_q.push_back({q1.first - q2.first,q1.second - q2.second});
    subbed_q.push_back({q2.first - q3.first,q2.second - q3.second});
    subbed_q.push_back({q3.first - q1.first,q3.second - q1.second});

    sort(subbed_p.begin(),subbed_p.end());
    sort(subbed_q.begin(),subbed_q.end());

    if(subbed_p != subbed_q)
        return false;
    
    vector<point> diff;
    diff.push_back({p2.first - p1.first,p2.second - p1.second});
    diff.push_back({p3.first - p1.first,p3.second - p1.second});
    diff.push_back({q1.first - p1.first,q1.second - p1.second});
    if(!corss_product(diff))
        return false;
    
    return true;
}




int main() {
    //ios::sync_with_stdio(false);
    //cin.tie(nullptr);


    int T;
    cin >> T;

    
    for(int i = 0; i < T; ++i)
    {
        point p1, p2,p3,q1,q2,q3;
        scanf("%lld %lld %lld %lld %lld %lld\n",&p1.first,&p1.second,&p2.first,&p2.second,&p3.first,&p3.second);
        scanf("%lld %lld %lld %lld %lld %lld\n",&q1.first,&q1.second,&q2.first,&q2.second,&q3.first,&q3.second);

        if(arcable(p1,p2,p3,q1,q2,q3))
            printf("Yes\n");
        else
            printf("No\n");
    }

    return 0;
}
