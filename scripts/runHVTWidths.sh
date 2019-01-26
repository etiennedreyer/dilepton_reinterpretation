cmd="./build/MakeHVTPlane"
#cmd="echo"

for file in data/merged_HVT_el_result_nokFactor.root; do # data/*merged_HVT_el_result_*.root; do
    for mass in '3000' '4000' '5000'; do

        ${cmd} -file ${file} \
               -mass ${mass} \
               -xVar gTl -yVar gTq \
               -zVar "100*width/poleMass" -zMin 0 -zMax 10 \
               -path ${file}_widths_${mass}.root
    done
done
