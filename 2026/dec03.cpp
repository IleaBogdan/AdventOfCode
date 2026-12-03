#include"lib.h"
std::ifstream fin;
std::string path="date.in";
std::vector<std::string>input;
void lvl1(void){
    auto&m=input;
    int cnt=0,n=m.size();
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            if(m[i][j]=='#'){
                // start of square block
                for(int k=1;k+i<n&&k+j<n;++k){
                    if(m[i][j+k]=='#'&&m[i+k][j]=='#'&&m[i+k][j+k]=='#')++cnt;
                }
            }
        }
    }
    std::cout<<cnt<<"\n";
}
void lvl2(void){
    auto&m=input;
    int cnt=0,n=m.size();
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            if(m[i][j]=='#'){
                // start of square block
                for(int k=1;k+i<n&&k+j<n;++k){
                    for(int r=0;r<n;++r){
                        std::set<std::pair<int,int>>points;
                        points.insert({i,j});
                        int ni=i+r,nj=j+k;
                        if(ni<0||ni>=n||nj<0||nj>=n)continue;
                        if(points.count({ni,nj}))continue;
                        if(m[ni][nj]!='#')continue;
                        points.insert({ni,nj});
                        int nni=ni+k,nnj=nj-r;
                        if(nni<0||nni>=n||nnj<0||nnj>=n)continue;
                        if(points.count({nni,nnj}))continue;
                        if(m[nni][nnj]!='#')continue;
                        points.insert({nni,nnj});
                        int nnni=nni-r,nnnj=nnj-k;
                        if(nnni<0||nnni>=n||nnnj<0||nnnj>=n)continue;
                        if(points.count({nnni,nnnj}))continue;
                        if(m[nnni][nnnj]!='#')continue;
                        // std::cerr<<i<<" "<<j<<" // ";
                        // std::cerr<<ni<<" "<<nj<<" // ";
                        // std::cerr<<nni<<" "<<nnj<<" // ";
                        // std::cerr<<nnni<<" "<<nnnj<<"\n";
                        ++cnt;
                    }
                }
            }
        }
    }
    std::cout<<cnt<<"\n";
}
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