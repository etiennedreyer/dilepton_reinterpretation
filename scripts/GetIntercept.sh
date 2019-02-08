for file in 'HVT_merged_HVT_el_result_nokFactor_doWidthMatching_gTl_gTq_3000_ll_obs' 'HVT_merged_HVT_el_result_nokFactor_doWidthMatching_gTl_gTq_3000_ll_exp'; do

    echo ${file}
    root -b scripts/GetIntercept.C\(\"output/${file}.root\",\"graph_0_0_0\"\) | grep "Minimum value of" | tee    output/${file}.txt
    root -b scripts/GetIntercept.C\(\"output/${file}.root\",\"graph_1_0_0\"\) | grep "Minimum value of" | tee -a output/${file}.txt
    root -b scripts/GetIntercept.C\(\"output/${file}.root\",\"graph_2_0_0\"\) | grep "Minimum value of" | tee -a output/${file}.txt

done
