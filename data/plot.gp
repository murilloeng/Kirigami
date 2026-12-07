set grid
set key above
set xlabel "u_3 (m)"
set ylabel "{/Symbol l}"

set style line 1 linecolor rgb "#0000ff"

plot 'data/data.txt' using ($1) : ($2) with lines linestyle 1 notitle