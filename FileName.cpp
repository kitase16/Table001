#include <iostream>
#include <vector>
#include <cstdint>
#include <random>
#include <algorithm>

struct Table {
	std::vector<std::size_t> Table;
	std::vector<std::intmax_t> Values;
	std::intmax_t Size = 16;
};

void Init(Table& T) {
	T.Table.resize(T.Size);
	T.Values.resize(T.Size);

	std::size_t i = 0;
	for(auto& o:T.Table){
		o = i;
		i++;
	}
	//std::size_t i = 0;
	i = 0;
	for(auto& o:T.Values){
		o = i;
		i++;
	}
}

std::intmax_t Index(Table& T, std::size_t Idx) {
	return T.Values[T.Table[Idx]];
}

void Shuffle(Table& T,auto rnd) {
	std::shuffle(T.Table.begin(), T.Table.end(),rnd);
}

std::intmax_t Roll(Table& T,std::intmax_t P, std::intmax_t N) {
	
	std::intmax_t R = Index(T,P);
	
	for (std::intmax_t i = 0; i < N; i++) {
		R = Index(T, R);
	}

	return R;
}
std::intmax_t RollMax(Table& T,std::intmax_t P, std::intmax_t N) {
	
	std::intmax_t R = Index(T,P);
	
	for (std::intmax_t i = 0; i < N; i++) {
		Shuffle(T, std::mt19937(R));
		R = Index(T, R);
	}

	return R;
}


int main() {
	Table T;

	Init(T);
	Shuffle(T, std::mt19937());

	for (std::intmax_t i = 0; i < T.Size; i++) {
		std::cout << Index(T, i) << std::endl;
	}

	return 0;
}