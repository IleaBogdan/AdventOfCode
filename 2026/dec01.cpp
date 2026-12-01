#include"lib.h"
std::ifstream fin;
std::vector<std::pair<int,int>>sids;
void lvl1(void){
	int x;
	std::unordered_map<int,int>ids;
	while(fin>>x){
		ids[x]++;
	}
	// std::vector<std::pair<int,int>>sids;
	for(const auto&it:ids){
		sids.push_back({it.first,it.second});
	}
	std::sort(sids.begin(),sids.end(),[](std::pair<int,int>p1,std::pair<int,int>p2){
		if(p1.second==p2.second)return p1.first>p2.first;
		return p1.second>p2.second;
	});
	for(int i=0;i<sids.size();++i){
		std::cerr<<sids[i].first<<" - "<<sids[i].second<<"|";
	}
	std::cerr<<"\n";
	std::cout<<sids[0].first*sids[1].first*sids[2].first<<std::endl;
}
void lvl2(void){
	int n=sids.size()-1;
	std::cout<<sids[n].first*sids[n-1].first*sids[n-2].first<<std::endl;
}
signed main(){
	fin.open("date.in");
	std::cout<<"Level 1: ";lvl1();
	std::cout<<"Level 2: ";lvl2();
	fin.close();
	return 0;
}
