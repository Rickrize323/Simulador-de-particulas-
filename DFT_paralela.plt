set size noratio
unset hidden3d
set title 'Espectro promedio - DFT paralelizada'
set xlabel 'Frecuencia (Hz)'
set ylabel 'Amplitud (dB)'
set grid
set key outside
set xzeroaxis lt -1 lw 1.5
set yzeroaxis lt -1 lw 1.5
set samples 500
set xrange [-1200:25200]
set yrange [-81.8447:35.2284]
plot 'DFT paralelizada_2d_0.dat' using 1:2 with lines lw 2 lc rgb 'blue' title 'DFT paralelizada'
