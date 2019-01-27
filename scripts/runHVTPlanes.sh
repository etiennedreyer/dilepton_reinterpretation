cmd="./build/MakeHVTPlane"
#cmd="echo"

for file in 'merged_HVT_el_result_nokFactor'; do
    for mass in '3000' '4000' '5000'; do

        ${cmd} -file "data/${file}.root" \
               -mass ${mass} \
               -xVar gTl -yVar gTq \
               -zVar "n_acc*1000*1000" \
               -path "output/plane_${file}_${mass}.root"
    done
done
