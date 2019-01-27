#cmd="./build/MakeHVTPlane"
cmd="echo"

for file in 'merged_HVT_el_result_nokFactor'; do
    for mass in '3000' '4000' '5000'; do
        for channel in 'ee' 'mm' 'll'; do
            for type in 'exp' 'obs'; do

                ${cmd} -file "data/${file}.root" \
                       -mass ${mass} \
                       -xVar gTl -yVar gTq \
                       -zVar "n_acc*1000*1000" \
                       -channel ${channel} \
                       -type ${type} \
                       -path "output/contour_${file}_${mass}_${channel}_${type}.root" \
                       -doWidthMatching
            done
        done
    done
done
