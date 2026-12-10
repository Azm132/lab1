#include <iostream>
#include <vector>
#include <algorithm> //для std::is_sorted
#include <windows.h>

int main() {
  SetConsoleCP(65001);
  SetConsoleOutputCP(65001);
  std::vector<int> list = {1, 2, 3, 4, 5}; //берем любой список для проверки
  
  if (std::is_sorted(list.begin(), list.end())) {
    std::cout << "Список отсортирован." << std::endl;
  } else {
    std::cout << "Список НЕ отсортирован." << std::endl;
  }

  return 0;
}