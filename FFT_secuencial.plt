set size noratio
unset hidden3d
set title 'Espectro promedio - FFT secuencial'
set xlabel 'Frecuencia (Hz)'
set ylabel 'Amplitud (dB)'
set grid
set key outside
set xzeroaxis lt -1 lw 1.5
set yzeroaxis lt -1 lw 1.5
set samples 500
set xrange [-1200:25200]
set yrange [-81.8458:35.2285]
plot 'FFT secuencial_2d_0.dat' using 1:2 with lines lw 2 lc rgb 'red' title 'FFT secuencial'
