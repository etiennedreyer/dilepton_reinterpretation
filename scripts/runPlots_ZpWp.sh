### "canvasclean" points to the executable from external plotting utility https://gitlab.cern.ch/edreyer/canvascleaner

dir="output/"
basenameZp="merged_HVT_el_result_nokFactor_doWidthMatching"
basenameWp="coupling_enu_converted_doWidthMatching"

#gTl_gTq plane (legend vertical):
canvasclean ${dir}HVT_${basenameWp}_gTl_gTq_3000_lnu_obs.dat ${dir}HVT_${basenameWp}_gTl_gTq_4000_lnu_obs.dat ${dir}HVT_${basenameWp}_gTl_gTq_5000_lnu_obs.dat ${dir}HVT_${basenameZp}_gTl_gTq_3000_ll_obs.dat ${dir}HVT_${basenameZp}_gTl_gTq_4000_ll_obs.dat ${dir}HVT_${basenameZp}_gTl_gTq_5000_ll_obs.dat

canvasclean ${dir}HVT_${basenameWp}_gTl_gTq_3000_lnu_exp.dat ${dir}HVT_${basenameWp}_gTl_gTq_4000_lnu_exp.dat ${dir}HVT_${basenameWp}_gTl_gTq_5000_lnu_exp.dat canvasclean ${dir}HVT_${basenameZp}_gTl_gTq_3000_ll_exp.dat ${dir}HVT_${basenameZp}_gTl_gTq_4000_ll_exp.dat ${dir}HVT_${basenameZp}_gTl_gTq_5000_ll_exp.dat

#gTl_gPhi plane (legend horizontal):
canvasclean ${dir}HVT_${basenameWp}_gTl_gPhi_3000_lnu_obs.dat ${dir}HVT_${basenameWp}_gTl_gPhi_4000_lnu_obs.dat ${dir}HVT_${basenameWp}_gTl_gPhi_5000_lnu_obs.dat canvasclean ${dir}HVT_${basenameZp}_gTl_gPhi_3000_ll_obs.dat ${dir}HVT_${basenameZp}_gTl_gPhi_4000_ll_obs.dat ${dir}HVT_${basenameZp}_gTl_gPhi_5000_ll_obs.dat

canvasclean ${dir}HVT_${basenameWp}_gTl_gPhi_3000_lnu_exp.dat ${dir}HVT_${basenameWp}_gTl_gPhi_4000_lnu_exp.dat ${dir}HVT_${basenameWp}_gTl_gPhi_5000_lnu_exp.dat canvasclean ${dir}HVT_${basenameZp}_gTl_gPhi_3000_ll_exp.dat ${dir}HVT_${basenameZp}_gTl_gPhi_4000_ll_exp.dat ${dir}HVT_${basenameZp}_gTl_gPhi_5000_ll_exp.dat

