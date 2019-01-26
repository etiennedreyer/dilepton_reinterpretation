for mass in '3000' '4000' '5000'; do

    ./build/MakeHVTPlane -file data/merged_HVT_el_result_nokFactor.root \
                         -mass ${mass} \
                         -xVar gTl -yVar gTq \
                         -zVar "100*width/poleMass" -zMin 0 -zMax 10 \
                         -path output/widths_HVT_el_result_nokFactor_${mass}.root
done
