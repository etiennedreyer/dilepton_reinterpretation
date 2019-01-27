cmd="./build/MakeHVTRatio"
#cmd="echo"

for mass in '3000' '4000' '5000'; do

    ${cmd} -fileNew "data/merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts.root_plane_${mass}.root" \
           -nameNew "hist2" \
           -fileOld "data/combination_2DCrossSecMaps_el/2DCrossSecGqGlPlane_t05_r05_gH_p0.root" \
           -nameOld "accepCrossSec_${mass}" \
           -path    "output/makeComparison_${mass}.root";
done
