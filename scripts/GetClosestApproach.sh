for file in 'HVT_merged_HVT_el_result_nokFactor_doWidthMatching_gTl_gPhi_3000_ll_obs' 'HVT_merged_HVT_el_result_nokFactor_doWidthMatching_gTl_gPhi_3000_ll_exp'; do

    echo ${file}
    root -b scripts/GetClosestApproach.C\(\"output/${file}.root\",\"graph_0_0_0\"\) | grep "Minimum distance" | tee    output/${file}.txt
    root -b scripts/GetClosestApproach.C\(\"output/${file}.root\",\"graph_1_0_0\"\) | grep "Minimum distance" | tee -a output/${file}.txt
    root -b scripts/GetClosestApproach.C\(\"output/${file}.root\",\"graph_2_0_0\"\) | grep "Minimum distance" | tee -a output/${file}.txt

done
