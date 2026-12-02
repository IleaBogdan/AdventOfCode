#include"lib.h"
std::ifstream fin;
std::string input,path="date.in";
const std::string waypoints="roygbv";
void lvl1(void){
    int idx=0;
    long long sum=0;
    auto wp2=waypoints+waypoints;
    for(const auto&c:input){
        for(int j=idx+1;j<wp2.size();++j){
            if(wp2[j]==c){
                sum+=abs(idx-j);
                idx=j;
                break;
            }
        }
        // std::cerr<<wp2[idx]<<" - ";
        idx%=6;
        // std::cerr<<wp2[idx]<<std::endl;
    }
    std::cout<<sum<<"\n";
}
void lvl2(void){
    std::sort(input.begin(),input.end(),[](const char&c1,const char&c2){
        const std::unordered_map<char,int>wpm={
            {'r',6},{'o',1},{'y',2},{'g',3},{'b',4},{'v',5},
        };
        return wpm.at(c1)>wpm.at(c2);
    });
    std::ofstream fout(path);
    fout<<input;
    fout.close();
    fin.open(path);
    fin>>input;
    fin.close();
    lvl1();
}
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    fin>>input;
    fin.close();
    std::cout<<"Level 1: ";lvl1();
    std::cout<<"Level 2: ";lvl2();
}