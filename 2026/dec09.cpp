#include"lib.h"
std::string path="date.in";
std::ifstream fin;
int n,m;
std::vector<std::string>mtx;
void lvl1(void);
void lvl2(void);
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    std::string s;
    while(fin>>s){
        mtx.push_back(s);
    }
    n=mtx.size();
    m=mtx[0].size();
    fin.close();
    std::cout<<"Level 1: ";lvl1();
    std::cout<<"Level 2: ";lvl2();
    return 0;
}
const std::unordered_map<char,int>base_tile_time={
    {'|',2},
    {'-',3},
    {'F',5},
    {'7',7},
    {'L',11},
    {'J',13},
};
void display_mtx(void){
    for(const auto&_:mtx){
        std::cerr<<_<<"\n";
    }
}
void lvl1(void){
    // display_mtx();
}
void lvl2(void){
}