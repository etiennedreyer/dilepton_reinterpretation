cmd="./build/MakeHVTPlane"
#cmd="echo"

doWidthMatching="_doWidthMatching"
#doWidthMatching=""

for file in 'coupling_enu_converted'; do
    for mass in '3000' '4000' '5000'; do
        for channel in 'lnu'; do
            for type in 'exp' 'obs'; do
                for plane in 'gTl_gTq' 'gTl_gPhi'; do

                    if [[ $plane == 'gTl_gTq' ]]
                    then
                        xVar='gTq'
                        yVar='gTl'
                        plane='0'
                    elif [[ $plane == 'gTl_gPhi' ]]
                    then
                        xVar='gPhi'
                        yVar='gTl'
                        plane='1'
                    fi

                    ${cmd} -file "data/${file}.root" \
                           -mass ${mass} \
                           -xVar ${xVar} -yVar ${yVar} \
                           -zVar "n_acc" \
                           -channel ${channel} \
                           -type ${type} \
                           -path "output/HVT_contour_${file}${doWidthMatching}_${yVar}_${xVar}_${mass}_${channel}_${type}.root" \
                           ${doWidthMatching}
                           #-width 3.0 \
                           #-limit 0.1 \
                           #-cond "plane==${plane}" \
                done
            done
        done
    done
done
