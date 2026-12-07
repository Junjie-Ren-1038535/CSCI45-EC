.global math
.type math, %function

math:
// extern "C" void math(char* arr1, char* arr2, char op, char* ans);
//                      x0          x1          w2       x3
  cmp w2, #'+'
  b.eq plus

  cmp w2, #'-'
  b.eq minus

  cmp w2, #'*'
  b.eq multiply

done:
  ret

plus:
  ld1 {v0.16b}, [x0]
  ld1 {v1.16b}, [x1]
  add v2.16b, v0.16b, v1.16b
  st1 {v2.16b}, [x3]
  b.al done

minus:
  ld1 {v0.16b}, [x0]
  ld1 {v1.16b}, [x1]
  sub v2.16b, v0.16b, v1.16b
  st1 {v2.16b}, [x3]
  b.al done

multiply:
  ld1 {v0.16b}, [x0]
  ld1 {v1.16b}, [x1]
  mul v2.16b, v0.16b, v1.16b
  st1 {v2.16b}, [x3]
  b.al done
ren_1038535@class-server:~/final$ ^C
ren_1038535@class-server:~/final$ cat Signal.cpp
#include <iostream>
#include <string>
#include <signal.h>
#include <cstdlib>
#include <ctime>
using namespace std;

extern "C" void math(char* arr1, char* arr2, char op, char* ans);

void sigint_handler(int SID){
  cout << "\n";
  char* arr1 = new char[16];
  char* arr2 = new char[16];
  char* ans = new char[16];
  for(int i = 0; i < 16; i++){
    arr1[i] = rand() % 10; // the largest number we can have is 9
                           // (range: 0 - 9)
    arr2[i] = rand() % 10;
  }
  math(arr1, arr2, '+', ans);
  for(int i = 0; i < 16; i++){
    cout << (int)arr1[i] << " + " << (int)arr2[i] << " = ";
    string answer = "";
    cin >> answer;
    int a = stoi(answer);
    if(ans[i] != a){
      cin.clear();
      cout << "DID YOU EVEN PASS ELEMENTARY MATH ? " << endl;
      return;
    }
  }
  cout << "WOW I CAN'T BELIEVE YOU CAN DO ELEMENTARY MATH!?!?" << endl;
  exit(0);
}
void sigquit_handler(int SID){
  cout << "\n";
  char* arr1 = new char[16];
  char* arr2 = new char[16];
  char* ans = new char[16];
  for(int i = 0; i < 16; i++){
    char a = rand() % 10; // the largest number we can have is 9
                           // (range: 0 - 9)
    char b = rand() % 10;

    if(a > b){
      arr1[i] = a;
      arr2[i] = b;
    } else{
      arr2[i] = a;
      arr1[i] = b;
    }
  }
  math(arr1, arr2, '-', ans);
  for(int i = 0; i < 16; i++){
    cout << (int)arr1[i] << " - " << (int)arr2[i] << " = ";
    string answer = "";
    cin >> answer;
    int a = stoi(answer);
    if(ans[i] != a){
      cin.clear();
      cout << "DID YOU EVEN PASS ELEMENTARY MATH ? " << endl;
      return;
    }
  }
  cout << "WOW I CAN'T BELIEVE YOU CAN DO ELEMENTARY MATH!?!?" << endl;
  exit(0);
}
void sigtstp_handler(int SID){
  cout << "\n";
  char* arr1 = new char[16];
  char* arr2 = new char[16];
  char* ans = new char[16];
  for(int i = 0; i < 16; i++){
    arr1[i] = rand() % 10; // the largest number we can have is 9
                           // (range: 0 - 9)
    arr2[i] = rand() % 10;
  }
  math(arr1, arr2, '*', ans);
  for(int i = 0; i < 16; i++){
    cout << (int)arr1[i] << " * " << (int)arr2[i] << " = ";
    string answer = "";
    cin >> answer;
    int a = stoi(answer);
    if(ans[i] != a){
      cin.clear();
      cout << "DID YOU EVEN PASS ELEMENTARY MATH ? " << endl;
      return;
    }
  }
  cout << "WOW I CAN'T BELIEVE YOU CAN DO ELEMENTARY MATH!?!?" << endl;
  exit(0);
}

int main () {
  srand(time(0));
  signal(SIGINT, sigint_handler);
  signal(SIGQUIT, sigquit_handler);
  signal(SIGTSTP, sigtstp_handler);

  while(true){
    pause();
  }
}
