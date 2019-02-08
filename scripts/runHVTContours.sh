cmd="./build/MakeHVTPlane"
#cmd="echo"

#gl-gq plane
#xVar='gTq'
#yVar='gTl'

#gf-gPhi plane
xVar='gPhi'
yVar='gTl'

doWidthMatching="_doWidthMatching"
#doWidthMatching=""

for file in 'merged_HVT_el_result_nokFactor'; do # 'merged_HVT_el_result' 'merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts'; do
    for mass in '3000' '4000' '5000'; do
        for channel in 'ee' 'mm' 'll'; do
            for type in 'exp' 'obs'; do

                ${cmd} -file "data/${file}.root" \
                       -mass ${mass} \
                       -xVar ${xVar} -yVar ${yVar} \
                       -zVar "n_acc*1000*1000" \
                       -channel ${channel} \
                       -type ${type} \
                       -path "output/contour_${file}${doWidthMatching}_${yVar}_${xVar}_${mass}_${channel}_${type}.root" \
                       -width 3.0 \
                       ${doWidthMatching}
            done
        done
    done
done
