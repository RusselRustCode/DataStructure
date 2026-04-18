#include <iostream>
struct Point {
  double x, y;
};

struct Triangle {
  struct Point pts[3];
  double square() const; // const показывает, что не изменяет поля
};

double Triangle::square() const { // говорит о том что принадлежит структуре triangle
                           // реализация
}

int main() { return 0; }
