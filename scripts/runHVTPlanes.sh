for mass in '3000' '4000' '5000'; do

    ./build/MakeHVTPlane -file data/merged_HVT_el_result_nokFactor.root \
                         -mass ${mass} \
                         -xVar gTl -yVar gTq \
                         -zVar n_acc*1000*1000 \
                         -path output/plane_HVT_el_result_nokFactor_${mass}.root
done
