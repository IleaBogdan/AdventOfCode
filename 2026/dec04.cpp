#include"lib.h"
std::ifstream fin;
std::string path="date.in";
std::vector<std::string>input;
void lvl1(void);
void lvl2(void);
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    std::string s;
    while(fin>>s){
        input.push_back(s);
    }
    fin.close();
    std::cout<<"Level 1: ";lvl1();
    std::cout<<"Level 2: ";lvl2();
    return 0;
}
bool can_split(const std::string&s,const int sz){
    std::unordered_map<int,char>keep;
    for(int i=0;i<sz;++i)keep[i]='?';
    // std::cerr<<sz<<" - "<<s<<"\n";
    for(int i=0;i<s.size();++i){
        if(s[i]=='?')continue;
        if(keep[i%sz]=='?')keep[i%sz]=s[i];
        else if(keep[i%sz]!=s[i])return false;
    }
    return true;
}
int find_barcode(const std::string&s){
    for(int i=1;i<=s.size();++i){
        if(can_split(s,i))return i;
    }
    return (int)s.size();
}
void lvl1(void){
    long long sum=0;
    for(const auto&s:input){
        sum+=find_barcode(s);
    }
    std::cout<<sum<<"\n";
}
void lvl2(void){
    std::string long_barcode="";
    for(const auto&s:input){
        long_barcode+=s;
    }
    std::cout<<find_barcode(long_barcode)<<"\n";
}