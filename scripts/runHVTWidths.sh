cmd="./build/MakeHVTPlane"
#cmd="echo"

#gl-gq plane
#xVar='gTq'
#yVar='gTl'

#gf-gPhi plane
xVar='gPhi'
yVar='gTl'

for file in 'merged_HVT_el_result_nokFactor'; do #'merged_HVT_el_result' 'merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts'; do
    for mass in '3000' '4000' '5000'; do

        ${cmd} -file "data/${file}.root" \
               -mass ${mass} \
               -xVar ${xVar} -yVar ${yVar} \
               -zVar "100*((poleMass-massMin)/2.)/poleMass" -zMin 0 -zMax 12 \
               -path "output/widths_${file}_${yVar}_${xVar}_${mass}.root"
    done
done
