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
