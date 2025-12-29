\* Problem: ULS_form1 *\

Minimize
 obj: + 3 x_0 + s_0 + 10 y_0 + 2 x_1 + 2 s_1 + 11 y_1 + 7 x_2 + 2 s_2
 + 13 y_2 + 2 x_3 + s_3 + 15 y_3 + 3 x_4 + 2 s_4 + 9 y_4

Subject To
 flow0: - s_0 + x_0 = 7
 flow1: - s_1 + x_1 + s_0 = 2
 flow2: - s_2 + x_2 + s_1 = 3
 flow3: - s_3 + x_3 + s_2 = 4
 flow4: - s_4 + x_4 + s_3 = 2
 cap0: - 18 y_0 + x_0 <= 0
 cap1: - 11 y_1 + x_1 <= 0
 cap2: - 9 y_2 + x_2 <= 0
 cap3: - 6 y_3 + x_3 <= 0
 cap4: - 2 y_4 + x_4 <= 0

Bounds
 0 <= y_0 <= 1
 0 <= y_1 <= 1
 0 <= y_2 <= 1
 0 <= y_3 <= 1
 0 <= y_4 <= 1

Generals
 y_0
 y_1
 y_2
 y_3
 y_4

End
