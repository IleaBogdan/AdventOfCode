#include"lib.h"
std::string path="date.in";
std::ifstream fin;
int n,m;
std::vector<std::string>matrix;
void lvl1(void);
void lvl2(void);
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    std::string s;
    while(fin>>s){
        matrix.push_back(s);
    }
    n=matrix.size();
    m=matrix[0].size();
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
    {'.',0},
    {'#',0}
};
long long __sum_type;
decltype(__sum_type)calculate_cost(const std::vector<std::string>&mtx){
    decltype(__sum_type)sum=0;
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            decltype(__sum_type)mult=i+1+1000*j;
            sum+=base_tile_time.at(mtx[i][j])*mult;
        }
    }
    return sum;
}
/*
. 0 .
3 X 1
. 2 .
*/
// 1 - 3
// 0 - 2
const std::unordered_map<int,char>idx_tile={
    {0,'#'},
    {(1<<0)|(1<<2),'|'},
    {(1<<1)|(1<<3),'-'},
    {(1<<1)|(1<<2),'F'},
    {(1<<2)|(1<<3),'7'},
    {(1<<0)|(1<<1),'L'},
    {(1<<0)|(1<<3),'J'},
    {(1<<0)|(1<<1)|(1<<2)|(1<<3),'.'}
};
const std::unordered_map<char,int>tile_idx={
    {'#',0},
    {'|',(1<<0)|(1<<2)},
    {'-',(1<<1)|(1<<3)},
    {'F',(1<<1)|(1<<2)},
    {'7',(1<<2)|(1<<3)},
    {'L',(1<<0)|(1<<1)},
    {'J',(1<<0)|(1<<3)},
    {'.',(1<<0)|(1<<1)|(1<<2)|(1<<3)}
};
void display_mtx(const std::vector<std::string>&mtx){
    for(const auto&_:mtx){
        std::cerr<<_<<"\n";
    }
}
std::vector<std::vector<int>>can_mapper(const std::vector<std::string>&mtx){
    std::vector<std::vector<int>>v;
    for(int i=0;i<n;++i){
        v.push_back({});
        for(int j=0;j<m;++j){
            v[i].push_back(tile_idx.at(mtx[i][j]));
            if(v[i][j]!=tile_idx.at('.'))continue;
            if(i==0)v[i][j]^=(1<<0);
            if(i==n-1)v[i][j]^=(1<<2);
            if(j==0)v[i][j]^=(1<<3);
            if(j==m-1)v[i][j]^=(1<<1);
        }
    }
    return v;
}
std::pair<std::vector<std::string>,std::vector<std::vector<int>>>solve_matrix(std::vector<std::string>mtx,std::vector<std::vector<int>>cm){
    bool changed=true;
    while(changed){
        // display_mtx();
        // std::cerr<<"===========================\n";
        changed=false;
        for(int i=0;i<n;++i){
            for(int j=0;j<m;++j){
                if(mtx[i][j]!='.')continue;
                int org=cm[i][j];
                if(i>0&&i<n-1&&j>0&&j<m-1){
                    // somewhere in the middle
                    if(cm[i][j]&(1<<0))if(!(cm[i-1][j]&(1<<2)))cm[i][j]^=(1<<0);
                    if(cm[i][j]&(1<<2))if(!(cm[i+1][j]&(1<<0)))cm[i][j]^=(1<<2);
                    if(cm[i][j]&(1<<3))if(!(cm[i][j-1]&(1<<1)))cm[i][j]^=(1<<3);
                    if(cm[i][j]&(1<<1))if(!(cm[i][j+1]&(1<<3)))cm[i][j]^=(1<<1);
                }else{
                    if(i==0){
                        if(cm[i][j]&(1<<2))if(!(cm[i+1][j]&(1<<0)))cm[i][j]^=(1<<2);
                        if(cm[i][j]&(1<<3))if(j>0)if(!(cm[i][j-1]&(1<<1)))cm[i][j]^=(1<<3);
                        if(cm[i][j]&(1<<1))if(j<m-1)if(!(cm[i][j+1]&(1<<3)))cm[i][j]^=(1<<1);
                    }
                    if(i==n-1){
                        if(cm[i][j]&(1<<0))if(!(cm[i-1][j]&(1<<2)))cm[i][j]^=(1<<0);
                        if(cm[i][j]&(1<<3))if(j>0)if(!(cm[i][j-1]&(1<<1)))cm[i][j]^=(1<<3);
                        if(cm[i][j]&(1<<1))if(j<m-1)if(!(cm[i][j+1]&(1<<3)))cm[i][j]^=(1<<1);
                    }
                    if(j==0){
                        if(cm[i][j]&(1<<1))if(!(cm[i][j+1]&(1<<3)))cm[i][j]^=(1<<1);
                        if(cm[i][j]&(1<<0))if(i>0)if(!(cm[i-1][j]&(1<<2)))cm[i][j]^=(1<<0);
                        if(cm[i][j]&(1<<2))if(i<n-1)if(!(cm[i+1][j]&(1<<0)))cm[i][j]^=(1<<2);
                    }
                    if(j==m-1){
                        if(cm[i][j]&(1<<3))if(!(cm[i][j-1]&(1<<1)))cm[i][j]^=(1<<3);
                        if(cm[i][j]&(1<<0))if(i>0)if(!(cm[i-1][j]&(1<<2)))cm[i][j]^=(1<<0);
                        if(cm[i][j]&(1<<2))if(i<n-1)if(!(cm[i+1][j]&(1<<0)))cm[i][j]^=(1<<2);
                    }
                }
                if(__builtin_popcount(cm[i][j])>2){
                    std::vector<std::pair<int,int>>trf={{-1,0},{0,1},{1,0},{0,-1},};
                    for(int idx1=0;idx1<4;++idx1){
                        if(!((1<<idx1)&cm[i][j]))continue;
                        const auto&t1=trf[idx1];
                        int ni1=i+t1.first,nj1=j+t1.second;
                        if(ni1<0||ni1>=n||nj1<0||nj1>=m)continue;
                        if(mtx[ni1][nj1]=='#'||mtx[ni1][nj1]=='.')continue;
                        int oidx1=(idx1+2)%4;
                        if(!(tile_idx.at(mtx[ni1][nj1])&(1<<oidx1)))continue;
                        for(int idx2=0;idx2<4;++idx2){
                            if(!((1<<idx2)&cm[i][j]))continue;
                            if(idx1==idx2)continue;
                            const auto&t2=trf[idx2];
                            int ni2=i+t2.first,nj2=j+t2.second;
                            if(ni2<0||ni2>=n||nj2<0||nj2>=m)continue;
                            if(mtx[ni2][nj2]=='#'||mtx[ni2][nj2]=='.')continue;
                            int oidx2=(idx2+2)%4;
                            if(!(tile_idx.at(mtx[ni2][nj2])&(1<<oidx2)))continue;
                            cm[i][j]=(1<<idx1)|(1<<idx2);
                        }
                    }
                }
                if(org!=cm[i][j]){
                    changed=true;
                }
            }
        }
        if(!changed)break;
        for(int i=0;i<n;++i){
            for(int j=0;j<m;++j){
                if(__builtin_popcount(cm[i][j])-2)continue;
                mtx[i][j]=idx_tile.at(cm[i][j]);
            }
        }
    }
    return std::make_pair(mtx,cm);
}
std::vector<std::vector<int>>costm;
void lvl1(void){
    // mtx[0][0]='F';
    // mtx[n-1][0]='L';
    // mtx[0][m-1]='7';
    // mtx[n-1][m-1]='J';
    costm=can_mapper(matrix);
    auto ans=solve_matrix(matrix,costm);
    matrix=ans.first;
    costm=ans.second;
    // for(int i=0;i<n;++i){
    //     for(int j=0;j<m;++j){
    //         std::cerr<<i<<" "<<j<<" - "<<
    //             (bool(costm[i][j]&(1<<0))?'U':'*')<<
    //             (bool(costm[i][j]&(1<<1))?'R':'*')<<
    //             (bool(costm[i][j]&(1<<2))?'D':'*')<<
    //             (bool(costm[i][j]&(1<<3))?'L':'*')<<std::endl;
    //     }
    // }
    // std::cerr<<iter_count<<std::endl;
    std::cout<<calculate_cost(matrix)<<"\n";
}
bool no_point(const std::vector<std::string>&mtx){
    for(int i=0;i<n;++i)for(int j=0;j<m;++j)if(mtx[i][j]=='.')return false;
    return true;
}
bool fits(const std::vector<std::string>&mtx,int i,int j,int bits){
    std::vector<std::pair<int,int>>trf={{-1,0},{0,1},{1,0},{0,-1}};
    for(int idx=0;idx<4;++idx){
        if(!((1<<idx)&bits))continue;
        int ni=i+trf[idx].first,nj=j+trf[idx].second;
        if(ni<0||ni>=n||nj<0||nj>=m)return false;
        const char&c=mtx[ni][nj];
        if(c=='#')return false;
        // if(c=='.')return false;
        if(c=='.')continue;
        int oidx=(idx+2)%4;
        if(!(tile_idx.at(c)&(1<<oidx)))return false;
    }
    return true;
}
std::vector<std::string>best_sol;
decltype(__sum_type)try_solve(std::vector<std::string>mtx,std::vector<std::vector<int>>cm){
    std::vector<std::pair<char,int>>pos={
        {'|',(1<<0)|(1<<2)},
        {'-',(1<<1)|(1<<3)},
        {'F',(1<<1)|(1<<2)},
        {'7',(1<<2)|(1<<3)},
        {'L',(1<<0)|(1<<1)},
        {'J',(1<<0)|(1<<3)},
    };
    decltype(__sum_type)ans=0x7fffffffffffffff;
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            if(mtx[i][j]=='.'){
                auto val=cm[i][j];
                for(const auto&p:pos){
                    if(!fits(mtx,i,j,p.second))continue;
                    mtx[i][j]=p.first;
                    cm[i][j]=p.second;
                    auto tmp=solve_matrix(mtx,cm);
                    if(!no_point(tmp.first)){
                        auto rz=try_solve(tmp.first,tmp.second);
                        ans=std::min(ans,rz);
                        if(ans==rz)best_sol=tmp.first;
                    }else{
                        auto rz=calculate_cost(tmp.first);
                        ans=std::min(ans,rz);
                        if(ans==rz)best_sol=tmp.first;
                    }
                }
                mtx[i][j]='.';
                cm[i][j]=val;
            }
        }
    }
    return ans;
}
void lvl2(void){
    // std::cerr<<std::endl;
    // display_mtx(matrix);
    std::cout<<try_solve(matrix,costm)<<"\n";
    display_mtx(best_sol);
}