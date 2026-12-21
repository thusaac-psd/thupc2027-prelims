#include <iostream>
#include <vector>
#include <string>
using namespace std;

int n=0,q=0;
class Dog{
public:
    long long ci;
    long long ti;
    int id;
    bool sleep;
    Dog(int c0,int t0,int id0):ci(c0),ti(t0),id(id0),sleep(false){}
    int SleepCheck(int slamount,int T){
        if(slamount>=ci||T==ti){
            sleep=true;
        }
        return sleep;
    }
};

vector<Dog*> doglist;
long long caltime(){
    for(int i = 0;i<n;i++){
        doglist[i]->sleep=false;
    }
    long long C=0,T=0;
    while(C<n){
        long long cnexttime=0;
        bool if_enter_sleep=false;
        for(int i=0;i<q;i++){
            if(!doglist[i]->sleep){
                int sleepstatus=doglist[i]->SleepCheck(C,T);
                if(sleepstatus){
                    if_enter_sleep=true;
                }
                cnexttime+=sleepstatus;
            }
            else{
                cnexttime+=1;
            }
        }
        if(!if_enter_sleep){
            T+=1;
            bool dea=true;
            for(int i = 0;i<n;i++){
                if(!doglist[i]->sleep){
                    if(doglist[i]->ti != -1){
                        dea=false;
                        break;
                    }
                }
            }
            if(dea){
                return -1;
            }
        }
        C=cnexttime;
    }
    return T;
}
int main() {
    cin>>n>>q;
    string result="";
    for(int i=0;i<n;i++){
        long long ci,ti;
        cin>>ci>>ti;
        Dog* d=new Dog(ci,ti,i);
        doglist.push_back(d);
    }
    result += (to_string(caltime())+'\n');
    for(int i=0;i<q;i++){
        int id;
        long long ci,ti;
        cin>>id>>ci>>ti;
        doglist[id-1]->ci=ci;
        doglist[id-1]->ti=ti;
        result += (to_string(caltime())+'\n');
    }
    cout<<result;
    return 0;
}
