set size noratio
unset hidden3d
set title 'Posicion X de las particulas'
set xlabel 'Tiempo (s)'
set ylabel 'Posicion X (m)'
set grid
set key outside
set xzeroaxis lt -1 lw 1.5
set yzeroaxis lt -1 lw 1.5
set samples 500
set xrange [-0.1:2.1]
set yrange [-0.05:1.05]
plot 'posicion_x_2d_0.dat' using 1:2 with lines lw 2 lc rgb 'red' title 'Particula A', 'posicion_x_2d_1.dat' using 1:2 with points pt 7 ps 1.3 lc rgb 'red' title 'Particula A', 'posicion_x_2d_2.dat' using 1:2 with points pt 7 ps 1.3 lc rgb 'blue' title 'Particula B', 'posicion_x_2d_3.dat' using 1:2 with lines lw 2 lc rgb 'blue' title 'Particula B'
