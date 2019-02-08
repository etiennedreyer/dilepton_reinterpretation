cmd="./build/MakeHVTPlane"
#cmd="echo"

#gl-gq plane
#xVar='gTq'
#yVar='gTl'

#gf-gPhi plane
xVar='gPhi'
yVar='gTl'

#for file in 'merged_HVT_el_result' 'merged_HVT_el_result_nokFactor' 'merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts'; do
for file in 'merged_HVT_el_result_nokFactor'; do
    for mass in '3000' '4000' '5000'; do

        ${cmd} -file "data/${file}.root" \
               -mass ${mass} \
               -xVar ${xVar} -yVar ${yVar} \
               -zVar "n_acc*1000*1000" -zMin "1e-8" -zMax "1e2" \
               -path "output/plane_${file}_${yVar}_${xVar}_${mass}.root" 
    done
done
