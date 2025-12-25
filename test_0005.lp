\ Uncapacitated Lot Sizing - Formulation 1
\ Instance n = 5

n = 5

d = [7, 2, 3, 4, 2]
f = [10, 11, 13, 15, 9]
p = [3, 2, 7, 2, 3]
h = [1, 2, 2, 1, 2]

----------------------------------------------------

Minimize
 obj: 10 y_0 + 3 x_0 + 1 s_0
    + 11 y_1 + 2 x_1 + 2 s_1
    + 13 y_2 + 7 x_2 + 2 s_2
    + 15 y_3 + 2 x_3 + 1 s_3
    + 9  y_4 + 3 x_4 + 2 s_4

Subject To
 flow0: x_0 - s_0 = 7
 flow1: s_0 + x_1 - s_1 = 2
 flow2: s_1 + x_2 - s_2 = 3
 flow3: s_2 + x_3 - s_3 = 4
 flow4: s_3 + x_4 - s_4 = 2

 cap0: x_0 - 18 y_0 <= 0
 cap1: x_1 - 11 y_1 <= 0
 cap2: x_2 - 9  y_2 <= 0
 cap3: x_3 - 6  y_3 <= 0
 cap4: x_4 - 2  y_4 <= 0

Bounds
 x_0 >= 0
 s_0 >= 0
 x_1 >= 0
 s_1 >= 0
 x_2 >= 0
 s_2 >= 0
 x_3 >= 0
 s_3 >= 0
 x_4 >= 0
 s_4 >= 0

Binary
 y_0
 y_1
 y_2
 y_3
 y_4

End
