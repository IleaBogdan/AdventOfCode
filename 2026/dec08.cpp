#include"lib.h"
#define int long long
std::ifstream fin;
std::string path="date.in",seed,password;
int start,length,i;
void lvl1(void);
void lvl2(void);
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    std::string s;
    fin>>seed>>seed>>s>>s>>start>>s>>s>>length;
    password=seed;
    i=1;
    fin.close();
    std::cout<<"Level 1: ";lvl1();
    std::cout<<"Level 2: ";lvl2();
    return 0;
}
void lvl1(void){
    // std::cerr<<seed<<" "<<start<<" "<<length<<std::endl;
    for(;password.size()<=start+length;++i){
        for(int j=i-2;j>=-1;--j){
            password+=password[i+j];
        }
        // std::cerr<<password<<"\n---------------------------\n";
    }
    // std::cout<<password<<"\n";
    for(int j=start-1;j<start+length-1;++j){
        std::cout<<password[j];
    }
    std::cout<<"\n";
}
int prev(int st,int sl){
    // password is generated like this:
    // password: [x]+[xx]+[xxx]+...
    //     step:  0   1    2    ...
    //    index:  0   1    3    ...
    // => index(n) = 1 + 2 + 3 + 4 + ... + n = (n*(n+1))/2
    // => n * (n+1) / 2 = st
    // n^2 + n - 2*st = 0
    st-=sl;
    int a=1,b=1,c=-2*st;
    int delta=b*b-4*a*c;
    int step=(int)((-b+std::sqrt(delta))/(2*a));
    return 2*step+(step*(step+1))/2-st;
}
int find_in_seed(int st,int sl){
    while(st>=sl){
        st=prev(st,sl);
        // std::cerr<<st<<std::endl;
    }
    return st;
}
void lvl2(void){
    start+=100000000000000;
    // each value is part of the seed so we can try to find each element from the password in the seed
    int sl=seed.size();
    std::string ans="";
    for(int i=0;i<length;++i){
        ans+=seed[find_in_seed(start-1+i,sl)];
    }
    std::cout<<ans<<"\n";
}