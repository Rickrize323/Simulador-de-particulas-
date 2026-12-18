set terminal wxt enhanced
set mouse
set size noratio
unset hidden3d
set title 'Grafica'
set xlabel 'x'
set ylabel 'y'
set grid
set key outside
set xzeroaxis lt -1 lw 1.5
set yzeroaxis lt -1 lw 1.5
set samples 500
set xrange [-0.05:1.05]
set yrange [-0.18018:3.78378]
plot (-x+2*exp(x)-1) with lines lw 2 lc rgb 'blue' title 'Solucion analitica', 'si_2d_1.dat' using 1:2 with points pt 7 ps 1.3 lc rgb 'green' title 'Solucion Euler', 'si_2d_2.dat' using 1:2 with lines lw 2 lc rgb 'green' title '', 'si_2d_3.dat' using 1:2 with points pt 7 ps 1.3 lc rgb 'red' title 'Error absoluto', 'si_2d_4.dat' using 1:2 with lines lw 2 lc rgb 'red' title ''
