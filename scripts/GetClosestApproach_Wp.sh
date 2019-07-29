path=output/HVT_contours_Wp

for file in 'HVT_coupling_enu_converted_doWidthMatching_gTl_gPhi_3000_lnu_obs' 'HVT_coupling_enu_converted_doWidthMatching_gTl_gPhi_3000_lnu_exp'; do

    echo ${file}
    root -b scripts/GetClosestApproach.C\(\"${path}/${file}.root\",\"graph_0_0_0\"\) | grep "Minimum distance" | tee    ${path}/${file}.txt
    root -b scripts/GetClosestApproach.C\(\"${path}/${file}.root\",\"graph_1_0_0\"\) | grep "Minimum distance" | tee -a ${path}/${file}.txt
    root -b scripts/GetClosestApproach.C\(\"${path}/${file}.root\",\"graph_2_0_0\"\) | grep "Minimum distance" | tee -a ${path}/${file}.txt

done
