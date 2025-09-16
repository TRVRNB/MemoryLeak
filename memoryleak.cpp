#include <iostream>
#include <thread>
#include <chrono>
#include <cmath>
// this leak should be about 3 GB if my math is right

void wait(int ms) {
  ms = std::round(ms / 3);
  for (int i = 0; i < 3; i++) {
    std::cout << "." << std::flush;
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
  }

  return;
}


struct memory_waster {
  double leak[8000];
};
  
void create_memory_leak(memory_waster* memory_leak){
  memory_leak = new memory_waster();
}

int main(){
  memory_waster* memory_leak;
  memory_leak = new memory_waster();
  for (int i = 0; i < 50000; i++){
    create_memory_leak(memory_leak);
    if (i % 2000 == 0){
      std::cout << (i * 8000) << " doubles created (" << (i * 64) << " MB) \n" << std::flush;
    }
  }
  wait(3000);
  std::cout << "Press enter/return to fix the memory leak: " << std::flush;
  char input[1];
  std::cin.get(input, 0);
  return 0;
}
