cmd="./build/MakeHVTPlane"
#cmd="echo"

for file in 'merged_HVT_el_result_nokFactor'; do
    for mass in '3000' '4000' '5000'; do

        ${cmd} -file "data/${file}.root" \
               -mass ${mass} \
               -xVar gTl -yVar gTq \
               -zVar "100*width/poleMass" -zMin 0 -zMax 10 \
               -path "output/widths_${file}_${mass}.root"
    done
done
