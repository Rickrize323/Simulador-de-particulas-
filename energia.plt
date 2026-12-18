set size noratio
unset hidden3d
set title 'Conservacion de energia'
set xlabel 'Tiempo (s)'
set ylabel 'Energia total'
set grid
set key outside
set xzeroaxis lt -1 lw 1.5
set yzeroaxis lt -1 lw 1.5
set samples 500
set xrange [-0.1:2.1]
set yrange [0.499999:0.5]
plot 'energia_2d_0.dat' using 1:2 with lines lw 2 lc rgb 'red' title 'Energia total'
