cmd="./build/MakeHVTRatio"
#cmd="echo"

for mass in '3000' '4000' '5000'; do

    ${cmd} -fileNew "output/plane_merged_HVT_el_result_10sqrtMass_nokFactor_noPtEtaCuts_gTq_gTl_${mass}.root" \
           -nameNew "hist2" \
           -fileOld "data/combination_2DCrossSecMaps_el/2DCrossSecGqGlPlane_t05_r05_gH_p0.root" \
           -nameOld "accepCrossSec_${mass}" \
           -path    "output/makeComparison_${mass}.root"
done
