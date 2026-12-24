#include <iostream>
#include <vector>
#include <unistd.h>

int main(){
    std::vector<int> nums (10'000'000, 42 );
    std::cout << nums.back() << '\n';
    sleep(2);
    return 0;
}