cmd="./build/MakeHVTPlane"
#cmd="echo"

#gl-gq plane
xVar='gTq'
yVar='gTl'

#gf-gPhi plane
#xVar='gPhi'
#yVar='gTl'

#for file in 'merged_HVT_el_result' 'merged_HVT_el_result_nokFactor' 'merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts'; do
for file in 'coupling_enu_converted'; do
    for mass in '3000' '4000' '5000'; do

        ${cmd} -file "data/${file}.root" \
               -mass ${mass} \
               -xVar ${xVar} -yVar ${yVar} \
               -zVar "n_acc" -zMin "1e-8" -zMax "1e2" \
               -channel "lnu" \
               -path "output/plane_${file}_${yVar}_${xVar}_${mass}_Wp.root" 
    done
done
