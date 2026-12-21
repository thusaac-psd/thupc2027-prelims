#include <bits/stdc++.h>
using namespace std;

struct p {
    int x,y;
};

bool cmp(p a,p b){
    if(a.x==b.x){
        return a.y<b.y;
    }
    return a.x<b.x;
}



struct tri {
    p a[4];
};
long long len_sq(p p1,p p2) {
    return 1ll*(p1.x - p2.x)*(p1.x - p2.x)+(p1.y - p2.y)*(p1.y - p2.y);
}
bool eq(tri a,tri b) {
    std::vector<long long> len1;
    std::vector<long long> len2;
    len1.push_back(len_sq(a.a[0],a.a[1]));
    len1.push_back(len_sq(a.a[0],a.a[2]));
    len1.push_back(len_sq(a.a[1],a.a[2]));
    len2.push_back(len_sq(b.a[0],b.a[1]));
    len2.push_back(len_sq(b.a[0],b.a[2]));
    len2.push_back(len_sq(b.a[1],b.a[2]));
    std::sort(len1.begin(),len1.end());
    std::sort(len2.begin(),len2.end());
    if(len1[0] != len2[0] || len1[1] != len2[1] || len1[2] != len2[2]) {
        return 0;
    }
    return 1;
}
int main() {
    int t;
    tri s,e;
    for(cin>>t;t--;) {
        cin>>s.a[0].x>>s.a[0].y>>s.a[1].x>>s.a[1].y>>s.a[2].x>>s.a[2].y;
        cin>>e.a[0].x>>e.a[0].y>>e.a[1].x>>e.a[1].y>>e.a[2].x>>e.a[2].y;
        sort(s.a,s.a+3,cmp);
        sort(e.a,e.a+3,cmp);

        bool flag=0;

        p svec1,svec2,evec1,evec2;
        p opt;
        
        evec1.x=e.a[0].x-e.a[1].x;
        evec2.x=e.a[0].x-e.a[2].x;
        evec1.y=e.a[0].y-e.a[1].y;
        evec2.y=e.a[0].y-e.a[2].y;

        opt.x=e.a[2].x-e.a[1].x;
        opt.y=e.a[2].y-e.a[1].y;

        svec1.x=s.a[0].x-s.a[1].x;
        svec2.x=s.a[0].x-s.a[2].x;
        svec1.y=s.a[0].y-s.a[1].y;
        svec2.y=s.a[0].y-s.a[2].y;

        if((evec2.x==svec2.x and evec2.y==svec2.y) and (evec1.x==svec1.x and evec1.y==svec1.y)){
            flag=1;
        }

        if(!flag){
            s.a[0].x=s.a[1].x+s.a[2].x-s.a[0].x,s.a[0].y=s.a[1].y+s.a[2].y-s.a[0].y;

            sort(s.a,s.a+3,cmp);

            svec1.x=s.a[0].x-s.a[1].x;
            svec2.x=s.a[0].x-s.a[2].x;
            svec1.y=s.a[0].y-s.a[1].y;
            svec2.y=s.a[0].y-s.a[2].y;

            if((evec2.x==svec2.x and evec2.y==svec2.y) and (evec1.x==svec1.x and evec1.y==svec1.y)){
                flag=1;
            } 
        }

        if(flag){
            p dis;
            dis.x=e.a[0].x-s.a[0].x;
            dis.y=e.a[0].y-s.a[0].y;
            /*
            if(((svec1.x==0 and dis.x==0) or (svec1.x!=0 and dis.x%svec1.x==0)) and ((svec1.y==0 and dis.y==0) or (svec1.y!=0 and dis.y%svec1.y==0))){
                int cal1=0,cal2=0;

                if(svec1.x){
                    cal1=dis.x/svec1.x;
                }
                if(svec1.y){
                    cal2=dis.y/svec1.y;                                         
                }
                if((cal1-cal2)%2==0){
                    printf("Yes\n");
                }
                else{
                    printf("No\n");
                }
            }
            else if(((svec2.x==0 and dis.x==0) or (svec2.x!=0 and dis.x%svec2.x==0)) and ((svec2.y==0 and dis.y==0) or (svec2.y!=0 and dis.y%svec2.y==0))){
                int cal1=0,cal2=0;

                if(svec2.x){
                    cal1=dis.x/svec2.x;
                }
                if(svec2.y){
                    cal2=dis.y/svec2.y;                                         
                }
                if((cal1-cal2)%2==0){
                    printf("Yes\n");
                }
                else{
                    printf("No\n");
                }
            }
            else{
                printf("No\n");
            }
            */

            int upr1=dis.x*svec2.y-dis.y*svec2.x;
            int dow1=svec1.x*svec2.y-svec2.x*svec1.y;

            if(dow1==0){
                printf("No\n");
                continue;
            }

            if(upr1%dow1==0){
                int a=upr1/dow1;
                int b=0;
                if((svec2.x!=0 or (dis.x-a*svec1.x)%svec2.x==0) and (svec2.y!=0 or (dis.y-a*svec1.y)%svec2.y==(dis.x-a*svec1.x)%svec2.x)){
                    b=(dis.x-a*svec1.x)/svec2.x;
                    printf("Yes\n");
                }
                else{
                    printf("No\n");
                }
            }
            else{
                printf("No\n");
            }
        }
        else{
            printf("No\n");
        }
    }
    return 0;
}